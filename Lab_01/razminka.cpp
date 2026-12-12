#include <iostream>
#include <string>

int main()
{
    std::string s = "01234";
    for (std::string::size_type i = s.size(); i > 0; --i)
    {
        std::cout << s[i - 1] << std::endl;
    }

    return 0;
}