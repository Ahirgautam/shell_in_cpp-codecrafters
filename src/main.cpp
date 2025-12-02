#include <iostream>
#include <string>
#include <algorithm>
#include <vector>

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
    else if (input.find("echo") == 0)
    {
      std::cout << input.substr(5) << std::endl;
    }
    else if (input.find("type") == 0)
    {
      std::string cmdName = input.substr(5);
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
      if (!isPrinted)
      {
        std::cout << cmdName << ": not found" << std::endl;
      }
    }
    else
    {
      std::cout << input << ": command not found" << std::endl;
    }
  }
}
