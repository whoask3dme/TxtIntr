#include <iostream>
#include <string>
#include <cmath> // для sin, cos, asin, acos, M_PI
#include <cstdlib> // для atof, exit

// Функция для вывода справки
void printHelp()
{
    std::cout << "Использование: ./calculator -o <операция> [-m <режим>] <операнд>\n";
    std::cout << "  -o, --operation  Выполняемая операция (arcsin, arccos)\n";
    std::cout << "  -m, --mode       Режим вывода результата (deg - градусы, rad - радианы). По умолчанию: rad\n";
    std::cout << "  <операнд>        Число (для arcsin и arccos должно быть в диапазоне [-1, 1])\n";
    std::cout << "  -h, --help       Показать эту справку и выйти\n";
    std::cout << "\nПримеры:\n";
    std::cout << "  ./calculator -o arcsin -m deg 0.5\n";
    std::cout << "  ./calculator --operation arccos --mode rad 0.2\n";
}

int main(int argc, char* argv[])
{
    std::string operation;
    std::string mode = "rad"; // Режим по умолчанию - радианы
    double operand;

    // Обработка аргументов
    for (int i = 1; i < argc; ++i) {
        std::string arg = argv[i];
        if (arg == "-h" || arg == "--help") {
            printHelp();
            return 0;
        } else if (arg == "-o" || arg == "--operation") {
            if (i + 1 < argc) {
                operation = argv[++i];
            } else {
                std::cerr << "Ошибка: после флага '" << arg << "' должно следовать название операции.\n";
                return 1;
            }
        } else if (arg == "-m" || arg == "--mode") {
            if (i + 1 < argc) {
                mode = argv[++i];
            } else {
                std::cerr << "Ошибка: после флага '" << arg << "' должно следовать название режима.\n";
                return 1;
            }
        } else {
            // Пытаемся интерпретировать аргумент как число (операнд)
            // atof возвращает 0.0 если не может преобразовать, это нужно учесть
            char* end;
            operand = std::strtod(argv[i], &end);
            if (*end != '\0') {
                // Аргумент не является числом
                std::cerr << "Ошибка: неизвестный аргумент или некорректный операнд: '" << arg << "'\n";
                printHelp();
                return 1;
            }
            // Проверяем, что это последний аргумент (должен быть только один операнд)
            if (i != argc - 1) {
                std::cerr << "Ошибка: ожидается ровно один операнд.\n";
                printHelp();
                return 1;
            }
        }
    }

    // Проверка, что все необходимые аргументы предоставлены
    if (operation.empty()) {
        std::cerr << "Ошибка: не указана операция.\n";
        printHelp();
        return 1;
    }
    // (Операнд уже проверен в цикле, operand содержит значение)

    // Проверка корректности режима
    if (mode != "rad" && mode != "deg") {
        std::cerr << "Ошибка: некорректный режим. Используйте 'rad' или 'deg'.\n";
        return 1;
    }

    // Проверка диапазона операнда для арксинуса и арккосинуса
    if (operand < -1.0 || operand > 1.0) {
        std::cerr << "Ошибка: операнд для операций arcsin и arccos должен быть в диапазоне [-1, 1].\n";
        return 1;
    }

    // Выполнение операции
    double result_rad; // Результат в радианах

    if (operation == "arcsin") {
        result_rad = std::asin(operand);
    } else if (operation == "arccos") {
        result_rad = std::acos(operand);
    } else {
        std::cerr << "Ошибка: неизвестная операция '" << operation << "'.\n";
        std::cerr << "Поддерживаемые операции: arcsin, arccos.\n";
        return 1;
    }

    // Преобразование результата, если режим - градусы
    double final_result = result_rad;
    if (mode == "deg") {
        final_result = result_rad * (180.0 / M_PI);
    }

    // Вывод результата
    std::cout << final_result << std::endl;

    return 0;
}
