#include <iostream>
#include <sqlite3.h>
#include <sstream>
#include <cstdlib>

int main() {
    // Заголовок для браузера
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

    // Подключение к базе данных SQLite
    sqlite3* db;
    char* errMsg = 0;

    if (sqlite3_open("my_database.db", &db)) {
        std::cerr << "Не удалось открыть базу данных: " << sqlite3_errmsg(db) << std::endl;
        return 1;
    }

    // Создание таблицы, если она не существует
    const char* sqlCreateTable = 
        "CREATE TABLE IF NOT EXISTS Students ("
        "id INTEGER PRIMARY KEY AUTOINCREMENT,"
        "name TEXT NOT NULL,"
        "age INTEGER NOT NULL);";

    sqlite3_exec(db, sqlCreateTable, 0, 0, &errMsg);

    // Вставка данных
    std::ostringstream query;
    query << "INSERT INTO Students (name, age) VALUES ('" << name << "', " << age << ");";
    
    if (sqlite3_exec(db, query.str().c_str(), 0, 0, &errMsg) != SQLITE_OK) {
        std::cerr << "Ошибка вставки данных: " << errMsg << std::endl;
        sqlite3_free(errMsg);
    }

    // Закрытие базы данных
    sqlite3_close(db);

    // Показ результата
    std::cout << "<h1>Данные успешно отправлены!</h1>";
    
    delete[] data;
    return 0;
}
