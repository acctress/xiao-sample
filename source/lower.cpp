#include <lower.hpp>

#include <xiao/ir/verifier.hpp>

#include <utility>

namespace lower
{
    using xiao::ir::Type;
    using xiao::ir::ValueRef;

    std::expected< xiao::ir::FunctionRef, std::string > ASTLowerer::lower_function( const std::string_view             name,
                                                                                   const std::span< const ast::Stmt > body )
    {
        const auto ref = m_module.declare( name, Type::i64, std::span< const xiao::ir::AbiParam > { } );
        auto      &fn  = *m_module.get( ref );

        //! every function starts in an entry block; the builder appends instructions to it
        m_builder.emplace( fn );
        m_builder->switch_to_block( m_builder->add_block( ) );

        for ( const auto &stmt : body )
            lower_stmt( stmt );

        m_builder->finalise( );
        m_builder.reset( );

        //! the verifier collects every error instead of stopping at the first
        xiao::ir::IRVerifier verifier;
        verifier.visit_function( fn );
        if ( !verifier.ok( ) )
        {
            std::string error;
            for ( const auto &e : verifier.errs )
                error += e.to_string( ) + "\n";
            return std::unexpected( std::move( error ) );
        }

        return ref;
    }

    ValueRef ASTLowerer::lower_expr( const ast::Expr &expr )
    {
        return std::visit( [ this ]( const auto &node )
        {
            //! visit the expression node, this could be IntegerLiteral
            return lower( node );
        }, expr );
    }

    void ASTLowerer::lower_stmt( const ast::Stmt &stmt )
    {
        std::visit( [ this ]( const auto &node )
        {
            //! visit the statement node, this could be ReturnStmt
            lower( node );
        }, stmt );
    }

    ValueRef ASTLowerer::lower( const ast::BinaryExpr &bin )
    {
        const auto lhs = lower_expr( *bin.lhs );
        const auto rhs = lower_expr( *bin.rhs );

        switch ( bin.op )
        {
            case ast::BinaryExpr::BinaryOp::Add : return m_builder->iadd( lhs, rhs );
            case ast::BinaryExpr::BinaryOp::Sub : return m_builder->isub( lhs, rhs );
            case ast::BinaryExpr::BinaryOp::Mul : return m_builder->imul( lhs, rhs );
            case ast::BinaryExpr::BinaryOp::Div : return m_builder->idiv( lhs, rhs );
        }

        std::unreachable( );
    }

    ValueRef ASTLowerer::lower( const ast::BooleanLiteral &literal )
    {
        //! xiao has no 1 bit type, so a boolean is an i8 holding 0 or 1
        return m_builder->iconst( Type::i8, literal.value );
    }

    ValueRef ASTLowerer::lower( const ast::FloatLiteral &literal )
    {
        return m_builder->f64const( literal.value );
    }

    ValueRef ASTLowerer::lower( const ast::IntegerLiteral &literal )
    {
        //! for IntegerLiteral expression node,
        //! create a constant int of type i64
        return m_builder->iconst( Type::i64, static_cast< std::uint64_t >( literal.value ) );
    }

    void ASTLowerer::lower( const ast::ReturnStmt &stmt )
    {
        //! on ReturnStmt, simply call "ret"
        //! and lower ReturnStmt.value for the return value
        m_builder->ret( lower_expr( stmt.value ) );
    }
} // namespace lower
