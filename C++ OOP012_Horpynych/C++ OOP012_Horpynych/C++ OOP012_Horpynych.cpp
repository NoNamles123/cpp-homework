/*
Horpynych Illia
Home Work - 012

Домашнє завдання
Завдання 1
Вивчити теорію з навчальних матеріалів 7ту та 8му
книжку (посилання також в майстаті і в кінці презентації).

Завдання 2 (оригінал завдання за посиланням)
Тема: Динамічні структури даних - черга
Створити імітаційну модель «зупинка маршрутних
таксі». Необхідно вводити наступну інформацію:
● середній час між появою пасажирів на зупинці в
різний час доби,
● середній час між появою маршруток на зупинці в
різний час доби,
● тип зупинки (кінцева чи ні).
Необхідно визначити:
● середній час перебування людини на зупинці,
● достатній інтервал часу між приїздом маршруток,
щоб на зупинці перебувало не більше N людей
одночасно.
Кількість вільних місць в маршрутці є випадковою
величиною.

Завдання 3 (оригінал завдання за посиланням)
Тема: Динамічні структури даних - однозв’язний список
Реалізуйте стек у вигляді однозв’язного списку.
Потрібно реалізувати типові операції з роботи зі стеком.
При переповненні стеку потрібно збільшувати його розмір
Решта задач на кристалики!

Завдання 4 (оригінал завдання за посиланням)
Тема: Динамічні структури даних - черга з пріоритетами
Розробити додаток, що імітує чергу друку принтера.
Повинні бути клієнти, що посилають запити на принтер, у
кожного з яких є свій пріоритет.
Кожен новий клієнт потрапляє в чергу залежно від
свого пріоритету. Необхідно зберігати статистику друку
(користувач, час) в окремій черзі. Передбачити виведення
статистики на екран.

Завдання 5 (оригінал завдання за посиланням)
Тема: Динамічні структури даних - однозв’язний список
В існуючий клас однозв’язного списку додати: операцію
клонування списку (функція повинна повертати адресу
голови клонованого списку), перевантажити оператор «+»
(оператор повинен повертати адресу голови нового списку,
що містить елементи обох списків для яких викликався
оператор), перевантажити оператор «*» (оператор повинен
повертати адресу голови нового списку, який містить тільки
загальні елементи обох списків для яких викликався
оператор).
*/

#include <iostream>
#include <string>
#include <random>
#include <iomanip>
#include <utility>
#include <limits>
#include <initializer_list>

using namespace std;

class PassengerQueue {
    struct Node {
        int arrivalMinute;
        Node* next;
        explicit Node(int time) : arrivalMinute(time), next(nullptr) {}
    };

    Node* first;
    Node* last;
    int count;

public:
    PassengerQueue() : first(nullptr), last(nullptr), count(0) {}
    PassengerQueue(const PassengerQueue&) = delete;
    PassengerQueue& operator=(const PassengerQueue&) = delete;

    ~PassengerQueue() {
        int ignored;
        while (dequeue(ignored)) {}
    }

    void enqueue(int arrivalMinute) {
        Node* node = new Node(arrivalMinute);
        if (last != nullptr) {
            last->next = node;
        }
        else {
            first = node;
        }
        last = node;
        ++count;
    }

    bool dequeue(int& arrivalMinute) {
        if (first == nullptr) return false;
        Node* old = first;
        arrivalMinute = old->arrivalMinute;
        first = first->next;
        if (first == nullptr) last = nullptr;
        delete old;
        --count;
        return true;
    }

    bool isEmpty() const { return first == nullptr; }
    int size() const { return count; }
};

struct DayPeriod {
    string name;
    int durationMinutes;
    double passengerInterval;
    double minibusInterval;
};

struct StopSettings {
    DayPeriod periods[3];
    bool terminal;
    int limitPeople;
};

struct StopResult {
    long long totalWaitMinutes;
    int boarded;
    int passengersArrived;
    int minibuses;
    int maxQueue;
    int leftWaiting;

    StopResult()
        : totalWaitMinutes(0), boarded(0), passengersArrived(0),
        minibuses(0), maxQueue(0), leftWaiting(0) {
    }

    double averageWait() const {
        return boarded == 0 ? 0.0 :
            static_cast<double>(totalWaitMinutes) / boarded;
    }
};

StopSettings defaultSettings() {
    StopSettings settings = {
        {
            { "Morning (06:00-10:00)", 240, 3.0, 7.0 },
            { "Day (10:00-16:00)", 360, 6.0, 12.0 },
            { "Evening (16:00-22:00)", 360, 3.0, 8.0 }
        },
        false,
        8
    };
    return settings;
}

StopResult simulateStop(const StopSettings& settings, unsigned seed,
    int fixedMinibusInterval = 0) {
    mt19937 generator(seed);
    uniform_real_distribution<double> probability(0.0, 1.0);
    uniform_int_distribution<int> terminalSeats(10, 25);
    uniform_int_distribution<int> regularSeats(1, 12);

    PassengerQueue passengers;
    StopResult result;
    int currentMinute = 0;

    for (int p = 0; p < 3; ++p) {
        const DayPeriod& period = settings.periods[p];

        for (int minute = 0; minute < period.durationMinutes; ++minute) {
            if (probability(generator) < 1.0 / period.passengerInterval) {
                passengers.enqueue(currentMinute);
                ++result.passengersArrived;
                if (passengers.size() > result.maxQueue) {
                    result.maxQueue = passengers.size();
                }
            }

            bool minibusArrived = fixedMinibusInterval > 0
                ? currentMinute % fixedMinibusInterval == 0
                : probability(generator) < 1.0 / period.minibusInterval;

            if (minibusArrived) {
                ++result.minibuses;
                int emptySeats = settings.terminal
                    ? terminalSeats(generator) : regularSeats(generator);

                while (emptySeats > 0 && !passengers.isEmpty()) {
                    int arrivalMinute = 0;
                    passengers.dequeue(arrivalMinute);
                    result.totalWaitMinutes += currentMinute - arrivalMinute;
                    ++result.boarded;
                    --emptySeats;
                }
            }
            ++currentMinute;
        }
    }

    result.leftWaiting = passengers.size();
    return result;
}

int findSuitableInterval(const StopSettings& settings) {
    const int trials = 12;
    for (int interval = 60; interval >= 1; --interval) {
        bool suitable = true;
        for (int trial = 0; trial < trials; ++trial) {
            StopResult result = simulateStop(settings,
                1250u + static_cast<unsigned>(trial), interval);
            if (result.maxQueue > settings.limitPeople ||
                result.leftWaiting > settings.limitPeople) {
                suitable = false;
                break;
            }
        }
        if (suitable) return interval;
    }
    return -1;
}

void showStopResult(const StopSettings& settings) {
    cout << "Stop type: " << (settings.terminal ? "Terminal" : "Regular") << '\n';
    cout << "Maximum allowed people: " << settings.limitPeople << '\n';
    for (int i = 0; i < 3; ++i) {
        const DayPeriod& p = settings.periods[i];
        cout << p.name << ": passenger every " << p.passengerInterval
            << " min, minibus every " << p.minibusInterval << " min\n";
    }

    StopResult result = simulateStop(settings, 2026u);
    cout << fixed << setprecision(2);
    cout << "Passengers arrived: " << result.passengersArrived << '\n';
    cout << "Passengers departed: " << result.boarded << '\n';
    cout << "Waiting after simulation: " << result.leftWaiting << '\n';
    cout << "Minibuses arrived: " << result.minibuses << '\n';
    cout << "Average wait for departed passengers: "
        << result.averageWait() << " minutes\n";
    cout << "Maximum people at stop: " << result.maxQueue << '\n';

    int interval = findSuitableInterval(settings);
    if (interval < 0) {
        cout << "No suitable interval found between 1 and 60 minutes.\n";
    }
    else {
        cout << "Largest suitable fixed interval (simulation estimate): "
            << interval << " minutes\n";
    }
}

class LinkedStack {
    struct Node {
        int value;
        Node* next;
        Node(int initialValue, Node* nextNode) : value(initialValue), next(nextNode) {}
    };

    Node* topNode;
    int count;
    int capacity;

public:
    explicit LinkedStack(int initialCapacity = 3)
        : topNode(nullptr), count(0),
        capacity(initialCapacity > 0 ? initialCapacity : 1) {
    }

    LinkedStack(const LinkedStack& other) : LinkedStack(other.capacity) {
        Node* reversed = nullptr;
        for (Node* node = other.topNode; node != nullptr; node = node->next) {
            reversed = new Node(node->value, reversed);
        }
        while (reversed != nullptr) {
            push(reversed->value);
            Node* old = reversed;
            reversed = reversed->next;
            delete old;
        }
    }

    LinkedStack& operator=(const LinkedStack& other) {
        if (this != &other) {
            LinkedStack copy(other);
            swap(topNode, copy.topNode);
            swap(count, copy.count);
            swap(capacity, copy.capacity);
        }
        return *this;
    }

    ~LinkedStack() { clear(); }

    void push(int value) {
        if (count == capacity) capacity *= 2;
        topNode = new Node(value, topNode);
        ++count;
    }

    bool pop(int& value) {
        if (topNode == nullptr) return false;
        Node* old = topNode;
        value = old->value;
        topNode = old->next;
        delete old;
        --count;
        return true;
    }

    bool peek(int& value) const {
        if (topNode == nullptr) return false;
        value = topNode->value;
        return true;
    }

    void clear() {
        int ignored;
        while (pop(ignored)) {}
    }

    bool isEmpty() const { return topNode == nullptr; }
    int size() const { return count; }
    int getCapacity() const { return capacity; }

    void display() const {
        for (Node* node = topNode; node != nullptr; node = node->next) {
            cout << node->value << ' ';
        }
        cout << '\n';
    }
};

struct PrintJob {
    string user;
    int priority;
    int pages;
};

struct PrintRecord {
    string user;
    int finishMinute;
    int durationMinutes;
};

class PrinterQueue {
    struct Node {
        PrintJob job;
        Node* next;
        explicit Node(const PrintJob& initialJob) : job(initialJob), next(nullptr) {}
    };

    Node* first;
    int count;

public:
    PrinterQueue() : first(nullptr), count(0) {}
    PrinterQueue(const PrinterQueue&) = delete;
    PrinterQueue& operator=(const PrinterQueue&) = delete;

    ~PrinterQueue() {
        PrintJob ignored;
        while (dequeue(ignored)) {}
    }

    void enqueue(const PrintJob& job) {
        Node* node = new Node(job);
        if (first == nullptr || job.priority > first->job.priority) {
            node->next = first;
            first = node;
        }
        else {
            Node* current = first;
            while (current->next != nullptr &&
                current->next->job.priority >= job.priority) {
                current = current->next;
            }
            node->next = current->next;
            current->next = node;
        }
        ++count;
    }

    bool dequeue(PrintJob& job) {
        if (first == nullptr) return false;
        Node* old = first;
        job = first->job;
        first = first->next;
        delete old;
        --count;
        return true;
    }

    void display() const {
        for (Node* node = first; node != nullptr; node = node->next) {
            cout << node->job.user << " (priority " << node->job.priority
                << ", pages " << node->job.pages << ")\n";
        }
    }

    bool isEmpty() const { return first == nullptr; }
    int size() const { return count; }
};

class PrintStatistics {
    struct Node {
        PrintRecord record;
        Node* next;
        explicit Node(const PrintRecord& initialRecord)
            : record(initialRecord), next(nullptr) {
        }
    };

    Node* first;
    Node* last;

public:
    PrintStatistics() : first(nullptr), last(nullptr) {}
    PrintStatistics(const PrintStatistics&) = delete;
    PrintStatistics& operator=(const PrintStatistics&) = delete;

    ~PrintStatistics() {
        while (first != nullptr) {
            Node* old = first;
            first = first->next;
            delete old;
        }
    }

    void enqueue(const PrintRecord& record) {
        Node* node = new Node(record);
        if (last != nullptr) last->next = node;
        else first = node;
        last = node;
    }

    void display() const {
        if (first == nullptr) {
            cout << "No completed print jobs.\n";
            return;
        }
        for (Node* node = first; node != nullptr; node = node->next) {
            int time = node->record.finishMinute;
            cout << node->record.user << " - finished at "
                << setfill('0') << setw(2) << (time / 60) % 24 << ':'
                << setw(2) << time % 60 << setfill(' ')
                << ", printing took " << node->record.durationMinutes
                << " min\n";
        }
    }
};

class Printer {
    PrinterQueue jobs;
    PrintStatistics history;
    int currentMinute;

public:
    Printer() : currentMinute(9 * 60) {}

    void addJob(const string& user, int priority, int pages) {
        jobs.enqueue({ user, priority, pages > 0 ? pages : 1 });
    }

    bool printNext() {
        PrintJob job;
        if (!jobs.dequeue(job)) return false;
        int duration = job.pages * 2;
        currentMinute += duration;
        history.enqueue({ job.user, currentMinute, duration });
        cout << "Printed for " << job.user << " (priority " << job.priority
            << ", " << job.pages << " pages)\n";
        return true;
    }

    void printAll() {
        while (printNext()) {}
    }

    void showQueue() const { jobs.display(); }
    void showStatistics() const { history.display(); }
};

class SinglyLinkedList {
public:
    struct Node {
        int value;
        Node* next;
        explicit Node(int initialValue) : value(initialValue), next(nullptr) {}
    };

private:
    Node* head;
    Node* tail;

    static void append(Node*& first, Node*& last, int value) {
        Node* node = new Node(value);
        if (last != nullptr) last->next = node;
        else first = node;
        last = node;
    }

    static bool contains(const Node* first, int value) {
        for (const Node* node = first; node != nullptr; node = node->next) {
            if (node->value == value) return true;
        }
        return false;
    }

public:
    SinglyLinkedList() : head(nullptr), tail(nullptr) {}

    SinglyLinkedList(const SinglyLinkedList& other)
        : head(nullptr), tail(nullptr) {
        for (Node* node = other.head; node != nullptr; node = node->next) {
            addBack(node->value);
        }
    }

    SinglyLinkedList& operator=(const SinglyLinkedList& other) {
        if (this != &other) {
            SinglyLinkedList copy(other);
            swap(head, copy.head);
            swap(tail, copy.tail);
        }
        return *this;
    }

    ~SinglyLinkedList() { deleteChain(head); }

    void addBack(int value) { append(head, tail, value); }

    void display() const { displayChain(head); }

    Node* clone() const {
        Node* newHead = nullptr;
        Node* newTail = nullptr;
        for (Node* node = head; node != nullptr; node = node->next) {
            append(newHead, newTail, node->value);
        }
        return newHead;
    }

    Node* operator+(const SinglyLinkedList& other) const {
        Node* newHead = nullptr;
        Node* newTail = nullptr;
        for (Node* node = head; node != nullptr; node = node->next) {
            append(newHead, newTail, node->value);
        }
        for (Node* node = other.head; node != nullptr; node = node->next) {
            append(newHead, newTail, node->value);
        }
        return newHead;
    }

    Node* operator*(const SinglyLinkedList& other) const {
        Node* newHead = nullptr;
        Node* newTail = nullptr;
        for (Node* node = head; node != nullptr; node = node->next) {
            if (contains(other.head, node->value) &&
                !contains(newHead, node->value)) {
                append(newHead, newTail, node->value);
            }
        }
        return newHead;
    }

    static void displayChain(const Node* first) {
        for (const Node* node = first; node != nullptr; node = node->next) {
            cout << node->value << ' ';
        }
        cout << '\n';
    }

    static void deleteChain(Node* first) {
        while (first != nullptr) {
            Node* old = first;
            first = first->next;
            delete old;
        }
    }
};

void showTask2() {
    cout << "TASK 2: MINIBUS STOP\n\n";
    StopSettings settings = defaultSettings();
    showStopResult(settings);
    cout << '\n';
}

void showTask3() {
    cout << "TASK 3: LINKED STACK\n\n";
    LinkedStack stack(3);
    for (int i = 1; i <= 6; ++i) stack.push(i * 10);
    cout << "Top to bottom: ";
    stack.display();
    cout << "Size: " << stack.size() << ", capacity: "
        << stack.getCapacity() << '\n';
    int value = 0;
    if (stack.peek(value)) cout << "Peek: " << value << '\n';
    if (stack.pop(value)) cout << "Pop: " << value << '\n';
    cout << "After pop: ";
    stack.display();
    LinkedStack copy(stack);
    cout << "Copied stack: ";
    copy.display();
    cout << '\n';
}

void showTask4() {
    cout << "TASK 4: PRIORITY PRINT QUEUE\n\n";
    Printer printer;
    printer.addJob("Illia", 1, 3);
    printer.addJob("Anna", 5, 2);
    printer.addJob("Oleh", 3, 4);
    printer.addJob("Maria", 5, 1);
    cout << "Queue (highest priority first):\n";
    printer.showQueue();
    cout << "\nPrinting:\n";
    printer.printAll();
    cout << "\nStatistics (separate FIFO queue):\n";
    printer.showStatistics();
    cout << '\n';
}

void showTask5() {
    cout << "TASK 5: SINGLY LINKED LIST\n\n";
    SinglyLinkedList first;
    SinglyLinkedList second;
    for (int n : { 1, 2, 3, 4, 4 }) first.addBack(n);
    for (int n : { 3, 4, 5, 6 }) second.addBack(n);
    cout << "First: ";
    first.display();
    cout << "Second: ";
    second.display();

    SinglyLinkedList::Node* cloned = first.clone();
    SinglyLinkedList::Node* sum = first + second;
    SinglyLinkedList::Node* common = first * second;

    cout << "Clone: ";
    SinglyLinkedList::displayChain(cloned);
    cout << "A + B: ";
    SinglyLinkedList::displayChain(sum);
    cout << "A * B (unique common elements): ";
    SinglyLinkedList::displayChain(common);

    SinglyLinkedList::deleteChain(cloned);
    SinglyLinkedList::deleteChain(sum);
    SinglyLinkedList::deleteChain(common);
    cout << '\n';
}

void customStopInput() {
    int choice = 0;
    cout << "Enter custom stop data? (1 - yes, 0 - no): ";
    if (!(cin >> choice) || choice != 1) return;

    StopSettings settings = defaultSettings();
    cout << "Stop type (1 - terminal, 0 - regular): ";
    int terminalInput = 0;
    if (!(cin >> terminalInput)) return;
    settings.terminal = (terminalInput != 0);

    cout << "Maximum simultaneous people N (positive integer): ";
    if (!(cin >> settings.limitPeople) || settings.limitPeople < 1) {
        cout << "Invalid N.\n";
        return;
    }

    for (int i = 0; i < 3; ++i) {
        DayPeriod& period = settings.periods[i];
        cout << period.name << "\n";
        cout << "  Average minutes between passengers (>= 1): ";
        if (!(cin >> period.passengerInterval) ||
            !(period.passengerInterval >= 1.0) ||
            period.passengerInterval > 100000.0) {
            cout << "Invalid interval.\n";
            return;
        }
        cout << "  Average minutes between minibuses (>= 1): ";
        if (!(cin >> period.minibusInterval) ||
            !(period.minibusInterval >= 1.0) ||
            period.minibusInterval > 100000.0) {
            cout << "Invalid interval.\n";
            return;
        }
    }
    cout << '\n';
    showStopResult(settings);
}

int main() {
    showTask2();
    showTask3();
    showTask4();
    showTask5();
    customStopInput();
    return 0;
}
