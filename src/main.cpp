#include <cstdio>
#include <filesystem>
#include <string>

int main(int argc, char** argv)
{
    if (argc < 2)
    {
        printf("Output dir path is needed.\n");
        return -1;
    }
    std::string output_dir{argv[1]};
    std::filesystem::create_directories(output_dir);
    return 0;
}
