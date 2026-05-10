#include "pch.h" 
#include "CppUnitTest.h"
#include <string>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;
using namespace std;

struct Time { int hours; int minutes; };
struct TrainInfo { int trainNumber; Time arrivalTime; int trackNumber; };
struct Node { TrainInfo data; Node* prev; Node* next; };

int timeToMinutes(Time t) { return t.hours * 60 + t.minutes; }
bool isTimeInRange(Time t, Time start, Time end) {
    return (timeToMinutes(t) >= timeToMinutes(start) && timeToMinutes(t) <= timeToMinutes(end));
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
    if (!head) { head = tail = newNode; }
    else { tail->next = newNode; newNode->prev = tail; tail = newNode; }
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
void deleteList(Node*& head, Node*& tail) {
    Node* current = head;
    while (current) { Node* nextNode = current->next; delete current; current = nextNode; }
    head = tail = nullptr;
}
namespace UnitTest1
{
    TEST_CLASS(TrainListTests)
    {
    public:

        TEST_METHOD(Test_TimeToMinutes)
        {
            Assert::AreEqual(495, timeToMinutes({ 8, 15 }));
            Assert::AreEqual(0, timeToMinutes({ 0, 0 }));
            Assert::AreEqual(750, timeToMinutes({ 12, 30 }));
        }

        TEST_METHOD(Test_IsTimeInRange)
        {
            Time start = { 8, 0 };
            Time end = { 10, 0 };

            Assert::IsTrue(isTimeInRange({ 9, 30 }, start, end));  
            Assert::IsTrue(isTimeInRange({ 8, 0 }, start, end));   
            Assert::IsTrue(isTimeInRange({ 10, 0 }, start, end));  
            Assert::IsFalse(isTimeInRange({ 11, 10 }, start, end)); 
        }

        TEST_METHOD(Test_AppendNode)
        {
            Node* head = nullptr;
            Node* tail = nullptr;

            appendNode(head, tail, { 101, {8, 15}, 0 });
            Assert::IsNotNull(head);
            Assert::IsTrue(head == tail);
            Assert::AreEqual(101, head->data.trainNumber);

            appendNode(head, tail, { 142, {9, 30}, 0 });
            Assert::IsTrue(head->next == tail);
            Assert::IsTrue(tail->prev == head);
            Assert::AreEqual(142, tail->data.trainNumber);

            deleteList(head, tail);
        }

        TEST_METHOD(Test_FilterTrains)
        {
            Node* head = nullptr;
            Node* tail = nullptr;

            appendNode(head, tail, { 101, {8, 15}, 0 });
            appendNode(head, tail, { 142, {9, 30}, 0 });
            appendNode(head, tail, { 205, {11, 45}, 0 }); 

            Node* filteredHead = nullptr;
            Node* filteredTail = nullptr;

            filterTrainsByTimeRange(head, { 8, 0 }, { 10, 0 }, filteredHead, filteredTail);

            Assert::IsNotNull(filteredHead);
            Assert::AreEqual(101, filteredHead->data.trainNumber);
            Assert::IsNotNull(filteredHead->next);
            Assert::AreEqual(142, filteredHead->next->data.trainNumber);
            Assert::IsNull(filteredHead->next->next); 

            deleteList(head, tail);
            deleteList(filteredHead, filteredTail);
        }
    };
}