/*
Horpynych Illia
Home Work - 010

Домашнє завдання
Завдання 1
Вивчити теорію з навчальних матеріалів 5ту книжку
(посилання також в майстаті і в кінці презентації).

Завдання 2
Створіть шаблонний клас матриця. Необхідно
реалізувати динамічне виділення пам’яті, очищення пам’яті,
заповнення матриці з клавіатури, заповнення випадковими
значеннями, вивід матриці, арифметичні операції за
допомогою перевантажених операторів (+, –, *, /), пошук
максимального та мінімального елементів.

Завдання 3
Розробити клас String. Клас повинен містити:
● Конструктори - всі можливі
● Деструктор
● Всі перегрузки +, -, =, ==, !=, <, >, >=, <=, <<, >> та
інші
● Додати методи для пошуку підстроки, повернути
символ з якого знайшло строку, та -1 якщо не
знайдено підстроку
● Отримати довжину строки
● Метод вставки підстроку в n-ну позицію
● Видалити підстроку з стрічки
● Метод для заміни символу та строки (наприклад
як це працює в редакторах документів )
*/

#include <iostream>
#include <iomanip>
#include <string>
#include <cstring>
#include <stdexcept>
#include <cstdlib>
#include <ctime>
#include <utility>
#include <sstream>
using namespace std;

template <typename T>
class Matrix {
    T** values;
    int rows;
    int columns;

    void allocate(int newRows, int newColumns) {
        if (newRows <= 0 || newColumns <= 0) {
            throw invalid_argument("Matrix dimensions must be positive");
        }

        T** temp = new T * [newRows] {};
        try {
            for (int i = 0; i < newRows; ++i) {
                temp[i] = new T[newColumns]{};
            }
        }
        catch (...) {
            for (int i = 0; i < newRows; ++i) {
                delete[] temp[i];
            }
            delete[] temp;
            throw;
        }
        values = temp;
        rows = newRows;
        columns = newColumns;
    }

    void checkSameSize(const Matrix& other) const {
        if (rows != other.rows || columns != other.columns) {
            throw invalid_argument("Matrix sizes do not match");
        }
    }

public:
    Matrix() : values(nullptr), rows(0), columns(0) {}

    Matrix(int rows, int columns) : Matrix() {
        allocate(rows, columns);
    }

    Matrix(const Matrix& other) : Matrix() {
        if (other.values == nullptr) return;
        allocate(other.rows, other.columns);
        for (int i = 0; i < rows; ++i) {
            for (int j = 0; j < columns; ++j) {
                values[i][j] = other.values[i][j];
            }
        }
    }

    Matrix(Matrix&& other) noexcept
        : values(other.values), rows(other.rows), columns(other.columns) {
        other.values = nullptr;
        other.rows = 0;
        other.columns = 0;
    }

    ~Matrix() {
        clear();
    }

    void clear() noexcept {
        for (int i = 0; i < rows; ++i) {
            delete[] values[i];
        }
        delete[] values;
        values = nullptr;
        rows = 0;
        columns = 0;
    }

    void swap(Matrix& other) noexcept {
        std::swap(values, other.values);
        std::swap(rows, other.rows);
        std::swap(columns, other.columns);
    }

    Matrix& operator=(const Matrix& other) {
        if (this != &other) {
            Matrix copy(other);
            swap(copy);
        }
        return *this;
    }

    Matrix& operator=(Matrix&& other) noexcept {
        if (this != &other) {
            clear();
            values = other.values;
            rows = other.rows;
            columns = other.columns;
            other.values = nullptr;
            other.rows = 0;
            other.columns = 0;
        }
        return *this;
    }

    void setSize(int newRows, int newColumns) {
        Matrix changed(newRows, newColumns);
        int commonRows = rows < newRows ? rows : newRows;
        int commonColumns = columns < newColumns ? columns : newColumns;
        for (int i = 0; i < commonRows; ++i) {
            for (int j = 0; j < commonColumns; ++j) {
                changed.values[i][j] = values[i][j];
            }
        }
        swap(changed);
    }

    int getRows() const { return rows; }
    int getColumns() const { return columns; }

    T& at(int row, int column) {
        if (row < 0 || column < 0 || row >= rows || column >= columns) {
            throw out_of_range("Matrix index out of range");
        }
        return values[row][column];
    }

    const T& at(int row, int column) const {
        if (row < 0 || column < 0 || row >= rows || column >= columns) {
            throw out_of_range("Matrix index out of range");
        }
        return values[row][column];
    }

    void fillFromKeyboard() {
        for (int i = 0; i < rows; ++i) {
            for (int j = 0; j < columns; ++j) {
                cout << "[" << i << "][" << j << "]: ";
                if (!(cin >> values[i][j])) {
                    throw runtime_error("Incorrect matrix input");
                }
            }
        }
    }

    void fillRandom(T minimum = T{}, T maximum = static_cast<T>(10)) {
        if (minimum > maximum) {
            throw invalid_argument("Incorrect random range");
        }
        for (int i = 0; i < rows; ++i) {
            for (int j = 0; j < columns; ++j) {
                double part = static_cast<double>(rand()) / (RAND_MAX + 1.0);
                values[i][j] = static_cast<T>(minimum + (maximum - minimum) * part);
            }
        }
    }

    void print() const {
        for (int i = 0; i < rows; ++i) {
            for (int j = 0; j < columns; ++j) {
                cout << setw(10) << values[i][j] << ' ';
            }
            cout << '\n';
        }
    }

    T findMin() const {
        if (values == nullptr) throw runtime_error("Empty matrix");
        T result = values[0][0];
        for (int i = 0; i < rows; ++i) {
            for (int j = 0; j < columns; ++j) {
                if (values[i][j] < result) result = values[i][j];
            }
        }
        return result;
    }

    T findMax() const {
        if (values == nullptr) throw runtime_error("Empty matrix");
        T result = values[0][0];
        for (int i = 0; i < rows; ++i) {
            for (int j = 0; j < columns; ++j) {
                if (values[i][j] > result) result = values[i][j];
            }
        }
        return result;
    }

    Matrix operator+(const Matrix& other) const {
        checkSameSize(other);
        Matrix result(rows, columns);
        for (int i = 0; i < rows; ++i) {
            for (int j = 0; j < columns; ++j) {
                result.values[i][j] = values[i][j] + other.values[i][j];
            }
        }
        return result;
    }

    Matrix operator-(const Matrix& other) const {
        checkSameSize(other);
        Matrix result(rows, columns);
        for (int i = 0; i < rows; ++i) {
            for (int j = 0; j < columns; ++j) {
                result.values[i][j] = values[i][j] - other.values[i][j];
            }
        }
        return result;
    }

    Matrix operator*(const Matrix& other) const {
        if (columns != other.rows) {
            throw invalid_argument("Matrix multiplication sizes do not match");
        }
        Matrix result(rows, other.columns);
        for (int i = 0; i < rows; ++i) {
            for (int j = 0; j < other.columns; ++j) {
                for (int k = 0; k < columns; ++k) {
                    result.values[i][j] += values[i][k] * other.values[k][j];
                }
            }
        }
        return result;
    }

    Matrix operator/(const Matrix& other) const {
        checkSameSize(other);
        Matrix result(rows, columns);
        for (int i = 0; i < rows; ++i) {
            for (int j = 0; j < columns; ++j) {
                if (other.values[i][j] == T{}) {
                    throw domain_error("Matrix division by zero");
                }
                result.values[i][j] = values[i][j] / other.values[i][j];
            }
        }
        return result;
    }
};

class String {
    char* text;
    size_t length;
    size_t capacity;

    void reserve(size_t newCapacity) {
        if (text != nullptr && newCapacity <= capacity) return;
        char* newText = new char[newCapacity + 1];
        if (length != 0) {
            memcpy(newText, c_str(), length);
        }
        newText[length] = '\0';
        delete[] text;
        text = newText;
        capacity = newCapacity;
    }

    void replaceAt(size_t position, size_t count, const String& replacement) {
        if (position > length) throw out_of_range("String position out of range");
        if (count > length - position) count = length - position;
        String inserted(replacement);
        size_t newLength = length - count + inserted.length;
        reserve(newLength);
        memmove(text + position + inserted.length,
            text + position + count,
            length - position - count + 1);
        if (inserted.length != 0) {
            memcpy(text + position, inserted.c_str(), inserted.length);
        }
        length = newLength;
    }

public:
    String() : String(static_cast<size_t>(80)) {}

    explicit String(size_t size)
        : text(new char[size + 1]), length(0), capacity(size) {
        text[0] = '\0';
    }

    String(const char* source) : String(strlen(source ? source : "")) {
        const char* safe = source ? source : "";
        length = strlen(safe);
        memcpy(text, safe, length + 1);
    }

    String(size_t count, char symbol) : String(count) {
        for (size_t i = 0; i < count; ++i) text[i] = symbol;
        length = count;
        text[length] = '\0';
    }

    String(const String& other) : String(other.c_str()) {}

    String(String&& other) noexcept
        : text(other.text), length(other.length), capacity(other.capacity) {
        other.text = nullptr;
        other.length = 0;
        other.capacity = 0;
    }

    ~String() {
        delete[] text;
    }

    void swap(String& other) noexcept {
        std::swap(text, other.text);
        std::swap(length, other.length);
        std::swap(capacity, other.capacity);
    }

    String& operator=(const String& other) {
        if (this != &other) {
            String copy(other);
            swap(copy);
        }
        return *this;
    }

    String& operator=(String&& other) noexcept {
        if (this != &other) {
            delete[] text;
            text = other.text;
            length = other.length;
            capacity = other.capacity;
            other.text = nullptr;
            other.length = 0;
            other.capacity = 0;
        }
        return *this;
    }

    String& operator=(const char* source) {
        String copy(source);
        swap(copy);
        return *this;
    }

    const char* c_str() const { return text ? text : ""; }
    size_t getLength() const { return length; }
    bool isEmpty() const { return length == 0; }

    char& operator[](size_t position) {
        if (position >= length) throw out_of_range("String index out of range");
        return text[position];
    }

    const char& operator[](size_t position) const {
        if (position >= length) throw out_of_range("String index out of range");
        return text[position];
    }

    void append(const String& other) {
        String part(other);
        reserve(length + part.length);
        if (part.length != 0) memcpy(text + length, part.c_str(), part.length);
        length += part.length;
        text[length] = '\0';
    }

    String operator+(const String& other) const {
        String result(*this);
        result.append(other);
        return result;
    }

    String& operator+=(const String& other) {
        append(other);
        return *this;
    }

    int find(const String& part, size_t startPosition = 0) const {
        if (startPosition > length) return -1;
        const char* found = strstr(c_str() + startPosition, part.c_str());
        return found ? static_cast<int>(found - c_str()) : -1;
    }

    void insert(size_t position, const String& part) {
        replaceAt(position, 0, part);
    }

    void erase(size_t position, size_t count) {
        replaceAt(position, count, String(""));
    }

    bool remove(const String& part) {
        if (part.length == 0) return false;
        int position = find(part);
        if (position == -1) return false;
        erase(static_cast<size_t>(position), part.length);
        return true;
    }

    String operator-(const String& part) const {
        String result(*this);
        result.remove(part);
        return result;
    }

    String& operator-=(const String& part) {
        remove(part);
        return *this;
    }

    void replace(char oldSymbol, char newSymbol) {
        for (size_t i = 0; i < length; ++i) {
            if (text[i] == oldSymbol) text[i] = newSymbol;
        }
    }

    void replace(const String& oldPart, const String& newPart) {
        String search(oldPart);
        String replacement(newPart);
        if (search.isEmpty()) return;
        size_t position = 0;
        while (position <= length) {
            int found = find(search, position);
            if (found < 0) break;
            replaceAt(static_cast<size_t>(found), search.length, replacement);
            position = static_cast<size_t>(found) + replacement.length;
        }
    }

    bool operator==(const String& other) const { return strcmp(c_str(), other.c_str()) == 0; }
    bool operator!=(const String& other) const { return !(*this == other); }
    bool operator<(const String& other) const { return strcmp(c_str(), other.c_str()) < 0; }
    bool operator>(const String& other) const { return other < *this; }
    bool operator<=(const String& other) const { return !(*this > other); }
    bool operator>=(const String& other) const { return !(*this < other); }
    bool operator!() const { return isEmpty(); }

    friend ostream& operator<<(ostream& out, const String& value) {
        return out << value.c_str();
    }

    friend istream& operator>>(istream& in, String& value) {
        std::string line;
        if (getline(in >> ws, line)) {
            value = line.c_str();
        }
        return in;
    }
};

int main() {
    srand(static_cast<unsigned int>(time(nullptr)));
    try {
        cout << "TASK 2 - MATRIX\n\n";
        Matrix<double> a(2, 2);
        a.at(0, 0) = 8;
        a.at(0, 1) = 6;
        a.at(1, 0) = 4;
        a.at(1, 1) = 2;

        Matrix<double> b(2, 2);
        b.at(0, 0) = 2;
        b.at(0, 1) = 3;
        b.at(1, 0) = 4;
        b.at(1, 1) = 1;

        cout << "Matrix A:\n";
        a.print();
        cout << "Matrix B:\n";
        b.print();
        cout << "A + B:\n";
        (a + b).print();
        cout << "A - B:\n";
        (a - b).print();
        cout << "A * B (matrix multiplication):\n";
        (a * b).print();
        cout << "A / B (element by element):\n";
        (a / b).print();
        cout << "Min A: " << a.findMin() << "\nMax A: " << a.findMax() << '\n';

        Matrix<int> randomMatrix(3, 3);
        randomMatrix.fillRandom(1, 20);
        cout << "Random 3x3 matrix:\n";
        randomMatrix.print();
        cout << "Min: " << randomMatrix.findMin() << ", Max: " << randomMatrix.findMax() << '\n';
        Matrix<int> copiedMatrix(randomMatrix);
        cout << "Copied matrix:\n";
        copiedMatrix.print();

        cout << "\nTASK 3 - STRING\n\n";
        String first("Hello world");
        String copied(first);
        cout << "First: " << first << "\nCopy: " << copied << '\n';
        cout << "Length: " << first.getLength() << '\n';
        cout << "Find 'world': " << first.find("world") << '\n';
        cout << "Find 'missing': " << first.find("missing") << '\n';
        first.insert(5, ", beautiful");
        cout << "After insert: " << first << '\n';
        first.remove("beautiful ");
        cout << "After remove: " << first << '\n';
        first.replace('o', '0');
        cout << "After character replace: " << first << '\n';
        first.replace("w0rld", "C++");
        cout << "After substring replace: " << first << '\n';
        cout << "Concatenation: " << first + String("!") << '\n';
        cout << "Subtraction: " << (String("one two three") - String("two ")) << '\n';
        String assigned;
        assigned = first;
        cout << "Assignment: " << assigned << '\n';
        cout << boolalpha;
        cout << "Equal: " << (assigned == first) << '\n';
        cout << "Not equal: " << (assigned != copied) << '\n';
        cout << "Less: " << (String("abc") < String("abd")) << '\n';
        cout << "Greater: " << (String("abd") > String("abc")) << '\n';
        cout << "Less or equal: " << (String("abc") <= String("abc")) << '\n';
        cout << "Greater or equal: " << (String("abc") >= String("abc")) << '\n';
        cout << "Empty: " << (!String("")) << '\n';
        cout << "Repeated: " << String(5, '*') << '\n';

        String userString;
        cout << "\nEnter your string: ";
        if (cin >> userString) {
            cout << "Your string: " << userString << '\n';
            cout << "Length: " << userString.getLength() << '\n';
        }

        if (cin) {
            cout << "\nTest keyboard matrix input? (1 - yes, 0 - no): ";
            int choice = 0;
            if (cin >> choice && choice == 1) {
                Matrix<double> keyboardMatrix(2, 2);
                keyboardMatrix.fillFromKeyboard();
                cout << "Matrix from keyboard:\n";
                keyboardMatrix.print();
            }
        }
    }
    catch (const exception& error) {
        cerr << "Error: " << error.what() << '\n';
        return 1;
    }
    return 0;
}
