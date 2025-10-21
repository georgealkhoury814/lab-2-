#include "header.h"
#include <ctime>
#include <cstdlib>
#include <string>
#include <iostream>

// Part 3: Implement Functions

// commit – Simulates git commit
void CommitHistory::commit(const std::string& message) {
    int hash = rand() % 10000;
    Commit* newCommit = new Commit(hash, message);

    if (!head) {
        head = newCommit;
    }
    else {
        Commit* current = head;
        while (current->next) {
            current = current->next;
        }
        current->next = newCommit;
    }
}

// log – Show all commits
void CommitHistory::log() const {
    Commit* current = head;
    if (!current) {
        std::cout << " (empty)" << std::endl;
        return;
    }
    while (current) {
        std::cout << current->hash << ": " << current->message;
        if (current->next) {
            std::cout << " <- ";
        }
        current = current->next;
    }
    std::cout << std::endl;
}

// reset – Simulates git reset --hard HEAD~1
void CommitHistory::reset() {
    if (!head) {
        std::cout << "No commits to reset." << std::endl;
        return;
    }
    if (!head->next) {
        delete head;
        head = nullptr;
        std::cout << "Last commit removed (reset)." << std::endl;
        return;
    }
    Commit* current = head;
    while (current->next->next) {
        current = current->next;
    }
    delete current->next;
    current->next = nullptr;
    std::cout << "Last commit removed (reset)." << std::endl;
}

// merge – Simulates merging two branches
CommitHistory CommitHistory::merge(const CommitHistory& branch1, const CommitHistory& branch2) {
    CommitHistory mergedHistory;

    // Create new nodes for branch1 and append to mergedHistory
    Commit* current1 = branch1.head;
    Commit* mergedCurrent = nullptr;

    while (current1) {
        Commit* newCommit = new Commit(current1->hash, current1->message);//why we are not using commit method?
        if (mergedHistory.head == nullptr) {
            mergedHistory.head = newCommit;
            mergedCurrent = newCommit;
        }
        else {
            mergedCurrent->next = newCommit;
            mergedCurrent = newCommit;
        }
        current1 = current1->next;
    }

    // Create new nodes for branch2 and append to mergedHistory
    Commit* current2 = branch2.head;
    while (current2) {
        Commit* newCommit = new Commit(current2->hash, current2->message);
        if (!mergedHistory.head) {
            mergedHistory.head = newCommit;
            mergedCurrent = newCommit;
        }
        else {
            mergedCurrent->next = newCommit;
            mergedCurrent = newCommit;
        }
        current2 = current2->next;
    }

    std::cout << "Branches merged." << std::endl;
    return mergedHistory;
}

// Destructor
CommitHistory::~CommitHistory() {
    Commit* current = head;
    while (current) {
        Commit* next = current->next;
        delete current;
        current = next;
    }
    head = nullptr;
}

// gitShow - Find a commit by hash
void CommitHistory::gitShow(int hash) const {
    Commit* current = head;
    while (current) {
        if (current->hash == hash) {
            std::cout << "Commit found: " << current->hash << ": " << current->message << std::endl;
            return;
        }
        current = current->next;
    }
    std::cout << "No commit found with hash: " << hash << std::endl;
}