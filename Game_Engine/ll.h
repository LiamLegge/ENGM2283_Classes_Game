#ifndef LL_H
#define LL_H

#include <iostream>

using namespace std;

template <typename T> class linkedList {
public:
	struct node {
		T data;
		node* next;
		node* prev;
		node() {
			next = NULL;
			prev = NULL;
		}
	};
	node* head;
	linkedList() : head(NULL) {}
	void insertFront(T val) {
		node* newNode = new node;
		newNode->data = val;
		newNode->next = head;
		head = newNode;
		if (head->next) head->next->prev = head; // Setup prev
	}
	void insertEnd(T val) {
		node* newNode = new node;
		newNode->data = val;
		if (!head) {
			head = newNode;
			return;
		}

		node* temp = head;
		while (temp->next) temp = temp->next; // Traverse entire ll
		temp->next = newNode;
		temp->next->prev = temp; // Setup prev
	}
	void insertPos(T val, int pos) {
		node* temp = head;
		for (int i = 2; i < pos; i++) /*Increment up to the element before*/ {
			if (!(temp->next)) return;
			temp = temp->next;
		}

		node* newNode = new node;
		newNode->data = val;
		newNode->next = temp->next;
		newNode->prev = temp;
		temp = newNode;
	}
	void deleteFront() {
		if (!head) return;
		node* temp = head;
		head = head->next;
		delete temp;
	}
	void deleteEnd() {
		if (!head) return;
		node* temp = head;
		while (temp->next) temp = temp->next;
		temp->prev->next = NULL;
		delete temp;
	}
	void deletePos(int pos) {
		if (!head) return;
		if (!head->next) { // Handle list one length 1 (special case)
			head = NULL;
			return;
		}
		if (pos == 0) { // delete head (special case)
			node* temp = head;
			head = head->next;
			delete temp;
			return;
		}
		node* temp = head;
		for (int i = 0; i < pos; i++) { //Increment up to the element
			if (!(temp->next)) return;
			temp = temp->next;
		}

		// Set next and prevs
			if (temp->next) temp->next->prev = temp->prev; // Check for EoL
			if (temp->prev) temp->prev->next = temp->next;

		delete temp;
	}
	void display(ostream& out) {
		node* temp = head;
		while (temp->next) {
			out << temp->data << ", ";
			temp = temp->next;
		}
		out << temp->data;
	}
	template <typename U>
	void displayEntity(ostream& out) { // Special method specifically for entities
		if (!head) return;
		node* temp = head;
		while (temp->next) {
			temp->data->display();
			out << ", ";
			temp = temp->next;
		}
		temp->data->display();
	}
	void purge() {
		node* temp = head;
		while (temp) {
			node* next = temp->next; // Store the next pointer
			delete temp;
			temp = next; // Advance temp to the stored next pointer
		}
		head = nullptr; // Important: reset the head pointer.
	}
	T& getPos(int i) const {
		node* temp = head;
		for (int j = 0; j < i; j++) temp = temp->next;
		return temp->data;
	}
	bool posExists(int i) const {
		if (!head) return false;
		node* temp = head;
		for (int j = 0; j < i; j++) {
			if (!temp->next) return false;
			temp = temp->next;
		}
		return true;
	}
	bool Empty(void) const {
		return (!head);
	}
	int count() {
		if (!head) return 0;
		node* temp = head;
		int i;
		for (i = 1; temp->next; i++) temp = temp->next;
		return i;
	}
	void sort() {
		if (!head || !head->next) return;

		bool swapped = true;
		node* lS = nullptr;

		while (swapped) {
			swapped = false;
			node* ptr = head;

			while (ptr->next != lS) {
				if (ptr->data.ent->getSPD() < ptr->next->data.ent->getSPD()) {
					T temp = ptr->data;
					ptr->data = ptr->next->data;
					ptr->next->data = temp;
					swapped = true;
				}
				ptr = ptr->next;
			}
			lS = ptr;
		}
	}
};

#endif