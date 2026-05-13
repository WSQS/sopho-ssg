#include <cstdio>
#include <filesystem>
#include <fstream>
#include <string>

int main(int argc, char** argv)
{
    if (argc < 2)
    {
        printf("Output dir path is needed.\n");
        return -1;
    }
    std::string output_dir_name{argv[1]};
    std::filesystem::path output_dir{output_dir_name};
    std::filesystem::create_directories(output_dir);
    auto path_index = output_dir / "index.html";
    std::ofstream ofstream_index{path_index};
    ofstream_index << R"(<!DOCTYPE html>
<html lang="en">
<head>
  <meta charset="UTF-8">
  <title>My First Webpage</title>
</head>
<body>
  <h1>Hello, World!</h1>
  <p>This is a simple English webpage.</p>
  <a href="https://www.example.com">Visit Example Website</a>
</body>
</html>
)";
    return 0;
}
