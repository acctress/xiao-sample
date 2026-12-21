#include <ast.hpp>
#include <lower.hpp>

#include <xiao-jit/module.hpp>
#include <xiao/codegen/context.hpp>
#include <xiao/isa/host.hpp>

#include <array>
#include <cstdio>
#include <iterator>
#include <print>
#include <string>

std::int32_t main( )
{
    //! return 69 + 92;
    const std::array< ast::Stmt, 1 > body = { ast::ReturnStmt { ast::BinaryExpr {
        .op  = ast::BinaryExpr::BinaryOp::Add,
        .lhs = std::make_unique< ast::Expr >( ast::IntegerLiteral { 69 } ),
        .rhs = std::make_unique< ast::Expr >( ast::IntegerLiteral { 92 } ),
    } } };

    lower::ASTLowerer lowerer;

    const auto result = lowerer.lower_function( "foo", body );
    if ( !result )
    {
        std::println( stderr, "ast lowering failed:\n{}", result.error( ) );
        return 1;
    }

    std::string text;
    lowerer.module( ).fmt( std::back_inserter( text ) );
    std::print( "{}", text );

    auto module = lowerer.take( );
    auto &fn    = *module.get( *result );

    xiao::jit::JITModule jit { xiao::jit::JITBuilder { xiao::isa::lookup_host( ) } };
    const auto           id = jit.declare_function( "foo", xiao::module::Linkage::Export, xiao::module::signature_of( fn ) );

    xiao::codegen::Context ctx { fn };
    if ( !id || !jit.define_function( *id, ctx ) || !jit.finalise_definitions( ) )
    {
        std::println( stderr, "compiling foo failed" );
        return 1;
    }

    auto *const foo = jit.get_finalised_function< std::int64_t( ) >( *id );
    std::println( "\nfoo() = {}", foo( ) );
}
