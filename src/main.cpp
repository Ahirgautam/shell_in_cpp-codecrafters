#include <iostream>
#include <string>
#include <algorithm>
#include <vector>
#include <sys/stat.h>
#include <sys/wait.h>
#include <unistd.h>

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
std::string findExecutable(const std::string &cmd)
{
    for (const std::string &dir : getPathDirs())
    {
        std::string fullPath = dir + "/" + cmd;
        if (isExecutable(fullPath))
        {
            return fullPath;
        }
    }
    return "";
}
std::string findFirstOcur(const std::string &str)
{
    int pos = str.find(" ");
    return input.substr(0, pos + 1);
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
            return;
        }
    }

    std::string execPath = findExecutable(cmdName);
    if (!execPath.empty())
    {
        std::cout << cmdName << " is " << execPath << std::endl;
        return;
    }

    std::cout << cmdName << ": not found" << std::endl;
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
        trim(input);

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
            std::string executable = findFirstOcur(input);
            std::string p = findExecutable(executable);
            if (!p.empty())
            {
                std::vector<srd::string> args;
                int s = 0, e;
                while ((e = input.find(" ", s)) != std::string::npos)
                {
                    args.push_back(input.substr(s, e));
                    s = e + 1;
                }
                pid_t pid = fork();
                execv(executable, args);
            }
            std::cout << input << ": command not found" << std::endl;
        }
    }
}
