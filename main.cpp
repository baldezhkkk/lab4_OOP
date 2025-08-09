#include "String.h"
#include <cctype>
#include <limits>


class ToUpper : public Transformer<char> {
public:
    char operator()(const char& ch) const override {
        return std::toupper(static_cast<unsigned char>(ch));
    }
};


struct ToLower {
    char operator()(const char& ch) const {
        return std::tolower(static_cast<unsigned char>(ch));
    }
};

bool safeReadInt(int& value) {
    std::cin >> value;
    if (std::cin.fail()) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return false;
    }
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    return true;
}


bool safeReadSizeT(size_t& value) {
    std::cin >> value;
    if (std::cin.fail()) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return false;
    }
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    return true;
}

void menu() {
    String<char> s1, s2;
    int choice;
    do {
        std::cout << "\n=== STRING MENU ===\n";
        std::cout << "1. Enter string s1\n";
        std::cout << "2. Enter string s2\n";
        std::cout << "3. Show strings\n";
        std::cout << "4. Concatenate s1 + s2\n";
        std::cout << "5. Repeat s1 * n\n";
        std::cout << "6. Substring from s1\n";
        std::cout << "7. Transform s1 to UPPERCASE\n";
        std::cout << "8. Transform s1 to lowercase (static)\n";
        std::cout << "0. Exit\n";
        std::cout << "Your choice: ";

        if (!safeReadInt(choice)) {
            std::cout << "Invalid input! Please enter a number.\n";
            continue;
        }

        switch (choice) {
        case 1:
            std::cout << "Enter s1: ";
            std::cin >> s1;
            break;
        case 2:
            std::cout << "Enter s2: ";
            std::cin >> s2;
            break;
        case 3:
            std::cout << "s1: " << s1 << "\n";
            std::cout << "s2: " << s2 << "\n";
            break;
        case 4:
            std::cout << "s1 + s2 = " << (s1 + s2) << "\n";
            break;
        case 5: {
            int n;
            std::cout << "Enter repeat count: ";
            if (!safeReadInt(n) || n <= 0) {
                std::cout << "Invalid repeat count! Must be a positive integer (greater than 0).\n";
                break;
            }
            std::cout << "Result: " << (s1 * n) << "\n";
            break;
        }
        case 6: {
            size_t pos, len;
            std::cout << "Enter position: ";
            if (!safeReadSizeT(pos)) {
                std::cout << "Invalid position!\n";
                break;
            }
            std::cout << "Enter length: ";
            if (!safeReadSizeT(len)) {
                std::cout << "Invalid length!\n";
                break;
            }
            try {
                std::cout << "Substring: " << s1.substr(pos, len) << "\n";
            } catch (const std::exception& e) {
                std::cout << "Error: " << e.what() << "\n";
            }
            break;
        }
        case 7: {
            ToUpper t;
            s1.apply(t);
            std::cout << "Result: " << s1 << "\n";
            break;
        }
        case 8: {
            ToLower t;
            s1.modify(t);
            std::cout << "Result: " << s1 << "\n";
            break;
        }
        case 0:
            std::cout << "Exiting...\n";
            break;
        default:
            std::cout << "Invalid choice! Please select a valid option.\n";
        }
    } while (choice != 0);
}

int main() {
    menu();
    return 0;
}
