#include "Deque.h"
#include <stdexcept> // for std::runtime_error

Deque::Deque() {
	head = tail = NULL;
	noOfItems = 0;
}

Deque::~Deque() {
	DequeNode* current = head;
	while (current != NULL) {
		DequeNode* next = current->next;
		delete current;
		current = next;
	}
	head = tail = NULL;
	noOfItems = 0;
}

void Deque::AddFront(int item) {
	DequeNode* newNode = new DequeNode(item);
	if (noOfItems == 0) {
		head = tail = newNode;
	}
	else {
		newNode->next = head;
		head->prev = newNode;
		head = newNode;
	}
	noOfItems++;
}

void Deque::AddRear(int item) {
	DequeNode* newNode = new DequeNode(item);
	if (noOfItems == 0) {
		head = tail = newNode;
	}
	else {
		newNode->prev = tail;
		tail->next = newNode;
		tail = newNode;
	}
	noOfItems++;
}

int Deque::RemoveFront() {
	if (IsEmpty()) {
		throw std::runtime_error(EMPTY_DEQUE_EXCEPTION);
	}

	int item = head->item;
	DequeNode* oldHead = head;

	if (noOfItems == 1) {	// Tek eleman varsa, baþ ve kuyruk NULL olur
		head = tail = NULL;
	}
	else {
		head = head->next; // Baþ düðümü bir sonraki düðüme taþý
		head->prev = NULL;
	}
	delete oldHead;
	noOfItems--;
	return item;
}

int Deque::RemoveRear() {
	if (IsEmpty()) {
		throw std::runtime_error(EMPTY_DEQUE_EXCEPTION);
	}

	int item = tail->item;
	DequeNode* oldTail = tail;

	if (noOfItems == 1) {
		head = tail = NULL; // Tek eleman varsa, baþ ve kuyruk NULL olur
	}
	else {
		tail = tail->prev; // Kuyruk düðümü bir önceki düðüme taþý
		tail->next = NULL;
	}

	delete oldTail;
	noOfItems--;
	return item;
}

int Deque::Front() {
	if (IsEmpty()) {
		throw std::runtime_error(EMPTY_DEQUE_EXCEPTION);
	}
	return head->item;
}

int Deque::Rear() {
	if (IsEmpty()) {
		throw std::runtime_error(EMPTY_DEQUE_EXCEPTION);
	}
	return tail->item;
}
