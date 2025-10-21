#include "header.h"
#include <iostream>
#include <cstdlib> // For rand(), srand()
#include <ctime>   // For time()

int main() {
    srand(time(0)); // For random hash generation

    CommitHistory master;
    master.commit("Initial commit");
    master.commit("Add README");
    master.commit("Implement login system");

    CommitHistory featureBranch;
    featureBranch.commit("Start feature X");
    featureBranch.commit("Fix bug in feature X");

    std::cout << "\n== Master Branch ==";
    master.log();

    std::cout << "\n== Feature Branch ==";
    featureBranch.log();

    std::cout << "\n== Reset last commit on master ==";
    master.reset();
    master.log();

    std::cout << "\n== Merged History ==";
    CommitHistory merged = CommitHistory::merge(master, featureBranch);
    merged.reset(); // Demonstrates a reset on the new merged branch
    merged.log();

    std::cout << "\n== Testing gitShow on Merged Branch ==";
    // To test gitShow, we need a hash. Let's find one from the master branch.
    // NOTE: The hash will change each time the program is run.
    master.gitShow(master.head->hash);

    std::cout << "\n== Master Branch Unchanged after merge==";
    master.log();

    std::cout << "\n== Feature Branch Unchanged after merge==";
    featureBranch.log();

    return 0;
}