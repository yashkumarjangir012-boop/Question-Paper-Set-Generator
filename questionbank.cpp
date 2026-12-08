#include <iostream>
#include <string>
#include <stdexcept>
#include <algorithm>

using namespace std;

class BankTooSmallException : public runtime_error {
public:
    BankTooSmallException(string msg) : runtime_error(msg) {}
};

class InvalidInputException : public invalid_argument {
public:
    InvalidInputException(string msg) : invalid_argument(msg) {}
};

class Question {
public:
    int id, marks;
    string topic, text;

    Question() : id(0), marks(0) {}

    Question(int qId, string qText, string qTopic, int qMarks) {
        if (qId <= 0 || qMarks <= 0 || qText.empty() || qTopic.empty())
            throw InvalidInputException("Invalid question details.");
        id = qId; text = qText; topic = qTopic; marks = qMarks;
    }

    int getTime() const {
        return marks * 2;
    }

    void display(int sNo) const {
        cout << sNo << ". [Q" << id << " | " << topic << " | " << marks << "m | " << getTime() << " mins] " << text << "\n";
    }
};

class PaperSet {
    string name;
    Question* list;
    int count, totalMarks, totalTime;

public:
    PaperSet() : list(nullptr), count(0), totalMarks(0), totalTime(0) {}
    ~PaperSet() { delete[] list; }

    void create(string setName, Question* bank, int* indices, int qCount) {
        delete[] list;
        name = setName;
        count = qCount;
        totalMarks = 0;
        totalTime = 0;
        list = new Question[count];

        for (int i = 0; i < count; i++) {
            list[i] = bank[indices[i]];
            totalMarks += list[i].marks;
            totalTime += list[i].getTime();
        }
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

public:
    QuestionBank(int cap) : capacity(cap), count(0) {
        if (cap <= 0) throw InvalidInputException("Capacity must be > 0.");
        bank = new Question[capacity];
    }

    ~QuestionBank() { delete[] bank; }

    void addQuestion(const Question& q) {
        if (count >= capacity) throw overflow_error("Bank is full.");
        for (int i = 0; i < count; i++)
            if (bank[i].id == q.id) throw InvalidInputException("Duplicate ID.");
        bank[count++] = q;
    }

    void displayAll() const {
        cout << "\n--- Question Bank (" << count << " questions) ---\n";
        for (int i = 0; i < count; i++) bank[i].display(i + 1);
    }

    PaperSet* generateSets(int numSets, int qPerSet) const {
        if (numSets <= 0 || qPerSet <= 0)
            throw InvalidInputException("Sets and questions per set must be > 0.");

        if (count < numSets * qPerSet)
            throw BankTooSmallException(
                "Need at least " + to_string(numSets * qPerSet) +
                " unique questions for " + to_string(numSets) + " sets.");

        int* idx = new int[count];
        for (int i = 0; i < count; i++) idx[i] = i;
        sort(idx, idx + count, [&](int a, int b) { return bank[a].marks < bank[b].marks; });

        PaperSet* sets = new PaperSet[numSets];
        int* chosen = new int[qPerSet];

        for (int s = 0; s < numSets; s++) {
            for (int q = 0; q < qPerSet; q++) {
                chosen[q] = idx[s + q * numSets];
            }
            sets[s].create("Set " + string(1, 'A' + s), bank, chosen, qPerSet);
        }

        delete[] idx;
        delete[] chosen;
        return sets;
    }
};

int main() {
    cout << "QuestionBank module ready.\n";
    return 0;
}