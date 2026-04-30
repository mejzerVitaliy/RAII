#include <iostream>
#include <string>
#include <fstream>

// Власний RAII-клас для керування ресурсом (наприклад, текстовим логом)
class Logger {
private:
    std::ofstream file_stream;
    std::string filename;

public:
    // Ресурс захоплюється при ініціалізації об'єкта
    Logger(const std::string& path) : filename(path) {
        file_stream.open(filename, std::ios::app);
        if (file_stream.is_open()) {
            std::cout << "[RAII] File '" << filename << "' opened." << std::endl;
        }
    }

    void log(const std::string& message) {
        if (file_stream.is_open()) {
            file_stream << "[LOG]: " << message << std::endl;
        }
    }

    // Ресурс автоматично звільняється при знищенні об'єкта
    ~Logger() {
        if (file_stream.is_open()) {
            file_stream.close();
            std::cout << "[RAII] File '" << filename << "' closed automatically by destructor." << std::endl;
        }
    }
};

void process_data() {
    // Об'єкт створюється на стеку
    Logger my_logger("log.txt");
    my_logger.log("Starting data processing...");

    // Навіть якщо тут виникне помилка або логіка завершиться раніше, 
    // деструктор Logger буде викликаний автоматично.
    std::cout << "Working inside function..." << std::endl;
}

int main() {
    std::cout << "Main: calling function." << std::endl;
    process_data();
    std::cout << "Main: function finished." << std::endl;

    return 0;
}