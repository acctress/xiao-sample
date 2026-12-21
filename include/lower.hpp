#pragma once

#include <ast.hpp>

#include <xiao/ir/builder.hpp>
#include <xiao/ir/module.hpp>

#include <expected>
#include <optional>
#include <span>
#include <string>
#include <string_view>

namespace lower
{
    class ASTLowerer
    {
    public:
        //! creates `i64 name()` and lowers `body` into it. returns xiao's verifier
        //! messages if the result isn't valid ir
        //! temporary until the ast has a function node
        std::expected< xiao::ir::FunctionRef, std::string > lower_function( std::string_view name, std::span< const ast::Stmt > body );

        const xiao::ir::IRModule &module( ) const { return m_module; }

        //! moves the finished xiao module out of the lowerer
        xiao::ir::IRModule take( ) { return std::move( m_module ); }

    private:
        //! visit the variants
        xiao::ir::ValueRef lower_expr( const ast::Expr &expr );
        void               lower_stmt( const ast::Stmt &stmt );

        //! overload per node
        xiao::ir::ValueRef lower( const ast::BinaryExpr &bin );
        xiao::ir::ValueRef lower( const ast::BooleanLiteral &literal );
        xiao::ir::ValueRef lower( const ast::IntegerLiteral &literal );
        xiao::ir::ValueRef lower( const ast::FloatLiteral &literal );
        void               lower( const ast::ReturnStmt &stmt );

        xiao::ir::IRModule                     m_module;
        std::optional< xiao::ir::IRBuilder > m_builder;
    };
} // namespace lower
