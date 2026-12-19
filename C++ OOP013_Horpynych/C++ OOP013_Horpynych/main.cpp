// Horpynych - Homework 013, 
/*
 Завдання 1
Вивчити теорію з навчальних матеріалів 9ту книжку
(посилання також в майстаті і в кінці презентації).
Завдання 2 (оригінал завдання за посиланням)
Завдання Реалізувати базу даних ДАІ по штрафних
квитанціях за допомогою бінарного дерева.
Ключем служитиме номер машини, значенням вузла —
список правопорушень.
Якщо квитанція додається в перший раз, то в дереві
з’являється новий вузол, а в списку дані по
правопорушенню; якщо немає, то дані заносяться в
існуючий список.
Необхідно також реалізувати такі операції:
■ Повний друк бази даних (за номерами машин і
списку правопорушень, що закріплені за ними);
■ Роздруківка даних за заданим номером;
■ Роздруківка даних за діапазоном номерів.
*/
#include <iostream>
#include <limits>
#include <list>
#include <string>
#include <utility>

using namespace std;

class FineDatabase {
  struct Node {
    string number;
    list<string> violations;
    Node *left;
    Node *right;
    Node(const string &n, const string &v)
        : number(n), left(nullptr), right(nullptr) {
      violations.push_back(v);
    }
  };
  Node *root = nullptr;
  static void clear(Node *p) {
    if (!p)
      return;
    clear(p->left);
    clear(p->right);
    delete p;
  }
  static void printNode(const Node *p) {
    cout << p->number << ":\n";
    for (const string &v : p->violations)
      cout << "  - " << v << '\n';
  }
  static void printAll(const Node *p) {
    if (!p)
      return;
    printAll(p->left);
    printNode(p);
    printAll(p->right);
  }
  static bool printRange(const Node *p, const string &low, const string &high) {
    if (!p)
      return false;
    bool found = false;
    if (low < p->number)
      found = printRange(p->left, low, high);
    if (low <= p->number && p->number <= high) {
      printNode(p);
      found = true;
    }
    if (high > p->number)
      found = printRange(p->right, low, high) || found;
    return found;
  }

public:
  FineDatabase() = default;
  ~FineDatabase() { clear(root); }
  FineDatabase(const FineDatabase &) = delete;
  FineDatabase &operator=(const FineDatabase &) = delete;
  void add(const string &number, const string &violation) {
    Node **p = &root;
    while (*p) {
      if (number == (*p)->number) {
        (*p)->violations.push_back(violation);
        return;
      }
      p = number < (*p)->number ? &(*p)->left : &(*p)->right;
    }
    *p = new Node(number, violation);
  }
  bool printByNumber(const string &number) const {
    const Node *p = root;
    while (p) {
      if (number == p->number) {
        printNode(p);
        return true;
      }
      p = number < p->number ? p->left : p->right;
    }
    return false;
  }
  bool printAll() const {
    if (!root)
      return false;
    printAll(root);
    return true;
  }
  bool printRange(string low, string high) const {
    if (low > high)
      swap(low, high);
    return printRange(root, low, high);
  }
};

int main() {
  FineDatabase db;
  db.add("AA1234BB", "Speeding");
  db.add("AA1234BB", "Parking violation");
  db.add("BC5555AA", "Red light");
  db.add("KA1111AA", "No seat belt");
  cout << "All receipts:\n";
  db.printAll();

  cout << "\nSearch AA1234BB:\n";
  db.printByNumber("AA1234BB");
  cout << "\nRange AA1234BB - BC5555AA:\n";
  db.printRange("AA1234BB", "BC5555AA");
  while (true) {
    cout << "\n1 Add receipt\n2 Print all\n3 Search number\n4 Print range\n0 "
            "Exit\n> ";
    string choice;
    if (!getline(cin, choice) || choice == "0")
      break;
    if (choice == "1") {
      string number, violation;
      cout << "Car number: ";
      getline(cin, number);
      cout << "Violation: ";
      getline(cin, violation);
      if (number.empty() || violation.empty())
        cout << "Empty value.\n";
      else
        db.add(number, violation);
    } else if (choice == "2") {
      if (!db.printAll())
        cout << "Database is empty." << endl;
    } else if (choice == "3") {
      string number;
      cout << "Car number: ";
      getline(cin, number);
      if (!db.printByNumber(number))
        cout << "Not found.\n";
    } else if (choice == "4") {
      string low, high;
      cout << "First number: ";
      getline(cin, low);
      cout << "Last number: ";
      getline(cin, high);
      if (!db.printRange(low, high))
        cout << "Not found." << endl;
    } else
      cout << "Unknown option.\n";
        
  }
}