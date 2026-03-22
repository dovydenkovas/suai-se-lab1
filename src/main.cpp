#include <iostream>


int main() {
 std::cout << "Content-Type: text/html;charset=utf-8\n\n";

    // Чтение данных из POST-запроса
    std::string inputData = getenv("CONTENT_LENGTH");
    int length = std::stoi(inputData);
    char* data = new char[length + 1];
    std::cin.read(data, length);
    data[length] = '\0';

    // Извлечение имени и возраста из данных POST
    std::string name;
    int age;
    std::istringstream iss(data);
    std::string token;

    // Парсинг данных формы
    while (std::getline(iss, token, '&')) {
        if (token.find("name=") == 0) {
            name = token.substr(5);
        }
        if (token.find("age=") == 0) {
            age = std::stoi(token.substr(4));
        }
    }
}
