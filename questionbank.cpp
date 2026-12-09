#include <iostream>
#include <string>
#include <stdexcept>
#include <algorithm>
#include <limits>

using namespace std;

class BankTooSmallException : public runtime_error {
public:
    BankTooSmallException(const string& msg) : runtime_error(msg) {}
};

class InvalidInputException : public invalid_argument {
public:
    InvalidInputException(const string& msg) : invalid_argument(msg) {}
};

class Question {
public:
    int id, marks;
    string topic, text;

    Question() : id(0), marks(0) {}

    Question(int qId, string qText, string qTopic, int qMarks) {
        if (qId <= 0 || qMarks <= 0 || qText.empty() || qTopic.empty())
            throw InvalidInputException("Invalid question details.");
        id = qId;
        text = qText;
        topic = qTopic;
        marks = qMarks;
    }

    int getTime() const {
        return marks * 2;
    }

    void display(int sNo) const {
        cout << sNo << ". [Q" << id << " | " << topic << " | "
             << marks << "m | " << getTime() << " mins] " << text << "\n";
    }
};

class PaperSet {
    string name;
    Question* list;
    int count, totalMarks, totalTime;

    void copyFrom(const PaperSet& other) {
        name = other.name;
        count = other.count;
        totalMarks = other.totalMarks;
        totalTime = other.totalTime;
        if (count > 0 && other.list != nullptr) {
            list = new Question[count];
            for (int i = 0; i < count; i++) list[i] = other.list[i];
        } else {
            list = nullptr;
            count = 0;
        }
    }

public:
    PaperSet() : list(nullptr), count(0), totalMarks(0), totalTime(0) {}

    PaperSet(const PaperSet& other) : list(nullptr), count(0), totalMarks(0), totalTime(0) {
        copyFrom(other);
    }

    PaperSet& operator=(const PaperSet& other) {
        if (this != &other) {
            delete[] list;
            list = nullptr;
            copyFrom(other);
        }
        return *this;
    }

    ~PaperSet() { delete[] list; }

    void create(string setName, Question* bank, int* indices, int qCount) {
        if (qCount <= 0 || bank == nullptr || indices == nullptr)
            throw InvalidInputException("Invalid parameters for paper set creation.");

        Question* newList = new Question[qCount];
        int newMarks = 0;
        int newTime = 0;

        for (int i = 0; i < qCount; i++) {
            newList[i] = bank[indices[i]];
            newMarks += newList[i].marks;
            newTime += newList[i].getTime();
        }

        delete[] list;
        list = newList;
        name = setName;
        count = qCount;
        totalMarks = newMarks;
        totalTime = newTime;
    }

    void display() const {
        int hrs = totalTime / 60;
        int mins = totalTime % 60;

        cout << "\n=== " << name << " (Total Marks: " << totalMarks << " | Total Time: ";
        if (hrs > 0) cout << hrs << " hr ";
        cout << mins << " mins) ===\n";

        for (int i = 0; i < count; i++) list[i].display(i + 1);
    }
};

class QuestionBank {
    Question* bank;
    int capacity, count;

    void copyFrom(const QuestionBank& other) {
        capacity = other.capacity;
        count = other.count;
        bank = new Question[capacity];
        for (int i = 0; i < count; i++) bank[i] = other.bank[i];
    }

public:
    QuestionBank(int cap) : capacity(cap), count(0) {
        if (cap <= 0) throw InvalidInputException("Capacity must be greater than 0.");
        bank = new Question[capacity];
    }

    QuestionBank(const QuestionBank& other) {
        copyFrom(other);
    }

    QuestionBank& operator=(const QuestionBank& other) {
        if (this != &other) {
            delete[] bank;
            copyFrom(other);
        }
        return *this;
    }

    ~QuestionBank() { delete[] bank; }

    void addQuestion(const Question& q) {
        if (count >= capacity) throw overflow_error("Bank is full.");
        for (int i = 0; i < count; i++)
            if (bank[i].id == q.id) throw InvalidInputException("Duplicate ID.");
        bank[count++] = q;
    }

    void displayAll() const {
        cout << "\n--- Question Bank (" << count << " / " << capacity << " questions) ---\n";
        for (int i = 0; i < count; i++) bank[i].display(i + 1);
    }

    PaperSet* generateSets(int numSets, int qPerSet) const {
        if (numSets <= 0 || qPerSet <= 0)
            throw InvalidInputException("Sets and questions per set must be greater than 0.");

        if (count < numSets * qPerSet)
            throw BankTooSmallException(
                "Need at least " + to_string(numSets * qPerSet) +
                " unique questions for " + to_string(numSets) + " sets.");

        int* idx = new int[count];
        for (int i = 0; i < count; i++) idx[i] = i;
        sort(idx, idx + count, [&](int a, int b) { return bank[a].marks < bank[b].marks; });

        PaperSet* sets = nullptr;
        int* chosen = nullptr;

        try {
            sets = new PaperSet[numSets];
            chosen = new int[qPerSet];

            for (int s = 0; s < numSets; s++) {
                for (int q = 0; q < qPerSet; q++) {
                    chosen[q] = idx[s + q * numSets];
                }
                sets[s].create("Set " + string(1, 'A' + s), bank, chosen, qPerSet);
            }
        } catch (...) {
            delete[] idx;
            delete[] chosen;
            delete[] sets;
            throw;
        }

        delete[] idx;
        delete[] chosen;
        return sets;
    }
};

void seedSampleQuestions(QuestionBank& qb) {
    Question samples[] = {
        Question(101, "Define encapsulation and give an example.", "OOP", 2),
        Question(102, "Explain the difference between stack and heap memory.", "Memory", 3),
        Question(103, "Write a function to reverse a singly linked list.", "Data Structures", 5),
        Question(104, "Compare virtual functions and pure virtual functions.", "OOP", 4),
        Question(105, "Analyze time complexity of merge sort in all cases.", "Algorithms", 5),
        Question(106, "What is a dangling pointer and how do you avoid it?", "Memory", 2),
        Question(107, "Explain RAII and why destructors are critical.", "OOP", 4),
        Question(108, "How does a binary search tree differ from a min-heap?", "Data Structures", 3),
        Question(109, "Describe deadlock conditions in operating systems.", "OS", 5),
        Question(110, "What is the role of the const qualifier in C++?", "C++ Basics", 2)
    };

    for (const auto& q : samples) {
        qb.addQuestion(q);
    }
}

void addCustomQuestion(QuestionBank& qb) {
    int id, marks;
    string topic, text;

    cout << "Enter Question ID: ";
    if (!(cin >> id)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        throw InvalidInputException("ID must be an integer.");
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "Enter Topic: ";
    getline(cin, topic);

    cout << "Enter Question Text: ";
    getline(cin, text);

    cout << "Enter Marks: ";
    if (!(cin >> marks)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        throw InvalidInputException("Marks must be an integer.");
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    qb.addQuestion(Question(id, text, topic, marks));
    cout << "Question added successfully.\n";
}

int main() {
    try {
        QuestionBank qb(20);
        seedSampleQuestions(qb);

        int choice = 0;
        do {
            cout << "\n===== Question Bank & Paper Generator =====\n";
            cout << "1. Display All Questions\n";
            cout << "2. Add New Question\n";
            cout << "3. Generate Paper Sets\n";
            cout << "4. Exit\n";
            cout << "Enter choice: ";

            if (!(cin >> choice)) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Invalid menu input. Please enter a number.\n";
                continue;
            }
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            try {
                if (choice == 1) {
                    qb.displayAll();
                } else if (choice == 2) {
                    addCustomQuestion(qb);
                } else if (choice == 3) {
                    int numSets, qPerSet;
                    cout << "Enter number of sets: ";
                    cin >> numSets;
                    cout << "Enter questions per set: ";
                    cin >> qPerSet;
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');

                    PaperSet* sets = qb.generateSets(numSets, qPerSet);
                    for (int s = 0; s < numSets; s++) {
                        sets[s].display();
                    }
                    delete[] sets;
                } else if (choice == 4) {
                    cout << "Exiting program.\n";
                } else {
                    cout << "Invalid choice. Select 1-4.\n";
                }
            } catch (const exception& ex) {
                cout << "[Error] " << ex.what() << "\n";
            }
        } while (choice != 4);

    } catch (const exception& ex) {
        cerr << "[Fatal Error] " << ex.what() << "\n";
        return 1;
    }

    return 0;
}
