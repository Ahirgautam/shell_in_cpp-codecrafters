#include <iostream>
#include <string>
#include <algorithm>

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
    else
    {
      std::cout << input << ": command not found" << std::endl;
    }
  }
}
