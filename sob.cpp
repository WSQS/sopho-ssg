#include "sob.hpp"
#include <cstdio>
#include <vector>

struct GxxContext
{
    static constexpr std::string_view cxx{"g++"};
    static constexpr sopho::StaticString obj_prefix{" -o "};
    static constexpr sopho::StaticString obj_postfix{".o"};
    static constexpr sopho::StaticString bin_prefix{" -o "};
    static constexpr sopho::StaticString build_prefix{"build/"};
};

struct ClContext
{
    static constexpr std::string_view cxx{"cl"};
    static constexpr sopho::StaticString obj_prefix{" /Fo:"};
    static constexpr sopho::StaticString obj_postfix{".obj"};
    static constexpr sopho::StaticString bin_prefix{" /Fe:"};
    static constexpr sopho::StaticString build_prefix{"build/"};
    static constexpr std::array<std::string_view, 1> cxxflags{"/std:c++17"};
};

struct SobSource
{
    static constexpr sopho::StaticString source{"sob.cpp"};
};
struct Sob
{
    using Dependent = std::tuple<SobSource>;
    static constexpr sopho::StaticString target{"sob"};
};
struct MainSource
{
    static constexpr sopho::StaticString source{"src/main.cpp"};
};
struct Main
{
    using Dependent = std::tuple<MainSource>;
    static constexpr sopho::StaticString target{"main"};
};
#if defined(_MSC_VER)
using CxxContext = ClContext;
#elif defined(__GNUC__)
using CxxContext = GxxContext;
#else
#endif

int main()
{
    auto commands_sob = sopho::CxxToolchain<CxxContext>::CxxBuilder<Sob>::build();
    auto commands_main = sopho::CxxToolchain<CxxContext>::CxxBuilder<Main>::build();
    std::vector<sopho::CompileCommand> commands;
    commands.assign(commands_sob.begin(), commands_sob.end());
    commands.insert(commands.end(), commands_main.begin(), commands_main.end());
    sopho::write_compile_commands_json("compile_commands.json", commands);
    return 0;
}
