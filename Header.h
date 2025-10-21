#ifndef COMMIT_H
#define COMMIT_H

#include <iostream>
#include <string>

// Part 1: Define the Commit Node
struct Commit {
    int hash;
    std::string message;
    Commit* next;

    Commit(int h, const std::string& msg) : hash(h), message(msg), next(nullptr) {}
};

// Part 2: Implement the CommitHistory Class
class CommitHistory {
private:
    

public:
    Commit* head;
    CommitHistory() : head(nullptr) {}
    ~CommitHistory();

    void commit(const std::string& message); // Simulates git commit (append)
    void log() const; // Show all commits
    void reset(); // Simulates git reset (delete last commit)
    static CommitHistory merge(const CommitHistory& branch1, const CommitHistory& branch2); // Simulates merging two branches
    void gitShow(int hash) const; // Add a method to find a commit by hash
};

#endif // COMMIT_H
