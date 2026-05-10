#include <iostream>
#include <Windows.h>
#include <string>
#include <iomanip>

using namespace std;

struct Time {
    int hours;
    int minutes;
};

struct TrainInfo {
    int trainNumber;
    Time arrivalTime;
    int trackNumber; 
};

struct Node {
    TrainInfo data;
    Node* prev;
    Node* next;
};

int timeToMinutes(Time t) {
    return t.hours * 60 + t.minutes;
}

bool isTimeInRange(Time t, Time start, Time end) {
    int tMins = timeToMinutes(t);
    int startMins = timeToMinutes(start);
    int endMins = timeToMinutes(end);
    return (tMins >= startMins && tMins <= endMins);
}

Node* createNode(TrainInfo data) {
    Node* newNode = new Node;
    newNode->data = data;
    newNode->prev = nullptr;
    newNode->next = nullptr;
    return newNode;
}

void appendNode(Node*& head, Node*& tail, TrainInfo data) {
    Node* newNode = createNode(data);
    if (!head) {
        head = tail = newNode;
    }
    else {
        tail->next = newNode;
        newNode->prev = tail;
        tail = newNode;
    }
}

void printList(Node* head, bool showTrackNumber) {
    if (!head) {
        cout << "Список порожній." << endl;
        return;
    }

    Node* current = head;
    while (current) {
        cout << "Потяг №" << current->data.trainNumber
            << " | Час прибуття: " << setfill('0') << setw(2) << current->data.arrivalTime.hours
            << ":" << setfill('0') << setw(2) << current->data.arrivalTime.minutes;

        if (showTrackNumber) {
            cout << " | Колія: " << current->data.trackNumber;
        }
        cout << endl;
        current = current->next;
    }
    cout << "------------------------------------------------" << endl;
}

void filterTrainsByTimeRange(Node* sourceHead, Time start, Time end, Node*& newHead, Node*& newTail) {
    Node* current = sourceHead;
    while (current) {
        if (isTimeInRange(current->data.arrivalTime, start, end)) {
            appendNode(newHead, newTail, current->data);
        }
        current = current->next;
    }
}

void assignTrackNumbers(Node* head) {
    Node* current = head;
    while (current) {
        cout << "Введіть номер колії для потягу №" << current->data.trainNumber << ": ";
        cin >> current->data.trackNumber;
        current = current->next;
    }
    cout << "------------------------------------------------" << endl;
}

void deleteList(Node*& head, Node*& tail) {
    Node* current = head;
    while (current) {
        Node* nextNode = current->next;
        delete current;
        current = nextNode;
    }
    head = nullptr;
    tail = nullptr;
}

int main() {
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);
    Node* allTrainsHead = nullptr;
    Node* allTrainsTail = nullptr;

    Node* filteredTrainsHead = nullptr;
    Node* filteredTrainsTail = nullptr;

    appendNode(allTrainsHead, allTrainsTail, { 101, {8, 15}, 0 });
    appendNode(allTrainsHead, allTrainsTail, { 142, {9, 30}, 0 });
    appendNode(allTrainsHead, allTrainsTail, { 205, {10, 45}, 0 });
    appendNode(allTrainsHead, allTrainsTail, { 98, {11, 10}, 0 });
    appendNode(allTrainsHead, allTrainsTail, { 12, {12, 00}, 0 });

    cout << "--- Загальний розклад прибуття потягів ---" << endl;
    printList(allTrainsHead, false); 

    Time startTime, endTime;
    cout << "Введіть початковий час діапазону (ГГ ХХ): ";
    cin >> startTime.hours >> startTime.minutes;
    cout << "Введіть кінцевий час діапазону (ГГ ХХ): ";
    cin >> endTime.hours >> endTime.minutes;
    cout << "------------------------------------------------" << endl;

    filterTrainsByTimeRange(allTrainsHead, startTime, endTime, filteredTrainsHead, filteredTrainsTail);

    if (!filteredTrainsHead) {
        cout << "У вказаний діапазон часу потяги не прибувають." << endl;
    }
    else {
        cout << "--- Призначення колій для потягів у вказаному діапазоні ---" << endl;
        assignTrackNumbers(filteredTrainsHead);

        cout << "--- Новий список потягів із вказаними коліями ---" << endl;
        printList(filteredTrainsHead, true); 
    }

    deleteList(allTrainsHead, allTrainsTail);
    deleteList(filteredTrainsHead, filteredTrainsTail);

    return 0;
}