# xiao-sample

A small program which lowers a hand-built AST into [xiao](https://github.com/acctress/xiao) IR,
then compiles it into memory and calls it. This sample can be built ontop of.

```cpp
const std::array< ast::Stmt, 1 > body = { ast::ReturnStmt { ast::BinaryExpr {
    .op  = ast::BinaryExpr::BinaryOp::Add,
    .lhs = std::make_unique< ast::Expr >( ast::IntegerLiteral { 69 } ),
    .rhs = std::make_unique< ast::Expr >( ast::IntegerLiteral { 92 } ),
} } };

...

auto result = lowerer.lower_function( "foo", body );
```

```
define @foo() -> i64 {
block0:
    %v0 = iconst.i64 69
    %v1 = iconst.i64 92
    %v2 = iadd %v0, %v1
    return %v2
}

foo() = 161
```

## Requirements

- CMake 3.25+
- A C++23 compiler (tested with clang++ on Windows, with Ninja)
- An x86-64 machine, Windows or Linux

xiao is header-only, and CMake fetches it from GitHub at `v0.2.0`, so there is nothing to install.

## Build

```bash
cmake -S . -B build -G Ninja -DCMAKE_CXX_COMPILER=clang++
```

```bash
cmake --build build
```

The program is written to `bin/exe/`. To build against a local xiao checkout instead, add
`-DFETCHCONTENT_SOURCE_DIR_XIAO=<path to xiao>` to the first command.

In CLion, put the same `-D...` options under
*Settings -> Build, Execution, Deployment -> CMake -> CMake options*.
