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

int main() {
    cout << "Question Paper Set Generator Initialized.\n";
    return 0;
}