#include <iostream>
#include <string>
#include <algorithm>
#include <vector>
#include <sys/stat.h>

#ifdef _WIN32
constexpr char PATH_LIST_SEPARATOR = ';';
#else
constexpr char PATH_LIST_SEPARATOR = ':';
#endif

void trim(std::string &str)
{
    while (!str.empty() && str[0] == ' ')
        str.erase(0, 1);
}
std::vector<std::string> getPathDirs()
{
    std::vector<std::string> dirs;
    const char *pathEnv = std::getenv("PATH");
    if (!pathEnv)
        return dirs;

    std::string path(pathEnv);
    size_t start = 0, end;

    while ((end = path.find(PATH_LIST_SEPARATOR, start)) != std::string::npos)
    {
        dirs.push_back(path.substr(start, end - start));
        start = end + 1;
    }
    dirs.push_back(path.substr(start));
    return dirs;
}
bool isExecutable(const std::string &path)
{
    struct stat st;
    return (stat(path.c_str(), &st) == 0) && (st.st_mode & S_IXUSR);
}
void handleType(std::string input)
{
    std::string cmdName = input.substr(5);

    trim(cmdName);

    std::vector<std::string> commands = {"echo", "type", "exit"};
    bool isPrinted = false;

    for (std::string command : commands)
    {
        if (command == cmdName)
        {
            std::cout << command << " is a shell builtin" << std::endl;
            isPrinted = true;
            break;
        }
    }

    for (std::string dir : getPathDirs())
    {
        std::string full_path = dir + "/" + cmdName;
        if (isExecutable(full_path))
        {
            std::cout << cmdName << " is " << full_path << std::endl;
            isPrinted = true;
            break;
        }
    }
    if (!isPrinted)
    {
        std::cout << cmdName << ": not found" << std::endl;
    }
}
int main()
{

    while (true)
    {
        std::cout << std::unitbuf;
        std::cerr << std::unitbuf;

        std::cout << "$ ";
        std::string input;
        std::getline(std::cin, input);

        if (input == "exit")
        {
            break;
        }
        else if (input.rfind("echo", 0) == 0)
        {
            std::cout << input.substr(5) << std::endl;
        }
        else if (input.find("type") == 0)
        {
            handleType(input);
        }
        else
        {
            std::cout << input << ": command not found" << std::endl;
        }
    }
}
