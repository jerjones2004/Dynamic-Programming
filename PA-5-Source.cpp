#include <iostream>
#include <vector>
#include <algorithm>
#include <chrono>
#include <iomanip>
#include <set>

using namespace std;

struct Task {
    int id;
    int start;
    int end;
    int value;
};

bool compareTasksByEnd(const Task& a, const Task& b) {
    if (a.end != b.end) 
        return a.end < b.end;
    return a.start < b.start;
}

int binarySearchLatestNonConflicting(const vector<Task>& tasks, int i) {
    int low = 0, high = i - 1;
    int latest = -1;
    while (low <= high) {
        int mid = low + (high - low) / 2;
        if (tasks[mid].end <= tasks[i].start) {
            latest = mid;
            if (mid + 1 < i && tasks[mid + 1].end <= tasks[i].start) {
                low = mid + 1;
            } else {
                break;
            }
        } else {
            high = mid - 1;
        }
    }
    return latest;
        
}

void bruteForceHelper(const vector<Task>& tasks, int index, vector<int>& currentSubset, int currentEarning, int& maxEarning, vector<vector<int>>& optimalSubsets) {
    if (index == tasks.size()) {
        if (currentEarning > maxEarning) {
            maxEarning = currentEarning;
            optimalSubsets.clear();
            optimalSubsets.push_back(currentSubset);
        }
        else if (currentEarning == maxEarning && currentEarning > 0) {
            optimalSubsets.push_back(currentSubset);
        }
        return;
    }
    bruteForceHelper(tasks, index + 1, currentSubset, currentEarning, maxEarning, optimalSubsets);

    bool compatible = true;
    if (!currentSubset.empty()) {
        int lastTaskIndex = currentSubset.back();
        if (tasks[lastTaskIndex].end > tasks[index].start) {
            compatible = false;
        }
    }
    if (compatible) {
        currentSubset.push_back(index);
        bruteForceHelper(tasks, index + 1, currentSubset, currentEarning + tasks[index].value, maxEarning, optimalSubsets);
        currentSubset.pop_back();
    }
}

struct MemoEntry {
    int maxVal;
    vector<vector<int>> solutions;
    bool computed = false;
};

void collectRecursiveSolutions(int i, const vector<Task>& tasks, const vector<int>& p, const vector<int>& memoVal, vector<int>& currentPath, vector<vector<int>>& allSolutions) {
    if (i < 0) {
        vector<int> sortedPath = currentPath;
        sort(sortedPath.begin(), sortedPath.end());
        allSolutions.push_back(sortedPath);
        return;
    }

    int includeVal = tasks[i].value + (p[i] != -1 ? memoVal[p[i]] : 0);
    int excludeVal = (i > 0) ? memoVal[i - 1] : 0;

    if (includeVal > excludeVal) {
        currentPath.push_back(i);
        collectRecursiveSolutions(p[i], tasks, p, memoVal, currentPath, allSolutions);
        currentPath.pop_back();
    }
    else if (includeVal == excludeVal) {
        if (p[i] != -1) {
            currentPath.push_back(i);
            collectRecursiveSolutions(p[i], tasks, p, memoVal, currentPath, allSolutions);
            currentPath.pop_back();
        }
        if (i > 0) {
            collectRecursiveSolutions(i - 1, tasks, p, memoVal, currentPath, allSolutions);
        }
    }
    else if (i > 0) {
        collectRecursiveSolutions(i - 1, tasks, p, memoVal, currentPath, allSolutions);
    }
}

int solveRecursiveMemo(int i, const vector<Task>& tasks, const vector<int>& p, vector<int>& memo) {
    if (i < 0) return 0;
    if (memo[i] != -1) return memo[i];

    int includeVal = tasks[i].value + (p[i] != -1 ? solveRecursiveMemo(p[i], tasks, p, memo) : 0);
    int excludeVal = (i > 0) ? solveRecursiveMemo(i - 1, tasks, p, memo) : 0;

    memo[i] = max(includeVal, excludeVal);
    return memo[i];
}

void collectNonRecursiveSolutions(int n, const vector<Task>& tasks, const vector<int>& p, const vector<int>& dp, vector<int>& currentPath, vector<vector<int>>& allSolutions) {
    if (n < 0) {
        vector<int> sortedPath = currentPath;
        sort(sortedPath.begin(), sortedPath.end());
        allSolutions.push_back(sortedPath);
        return;
    }

    int i = n;
    while (i >= 0) {
        int includeVal = tasks[i].value + (p[i] != -1 ? dp[p[i]] : 0);
        int excludeVal = (i > 0) ? dp[i - 1] : 0;

        if (includeVal > excludeVal) {
            currentPath.push_back(i);
            i = p[i];
        }
        else if (includeVal == excludeVal) {
            vector<int> pathCopy = currentPath;
            if (p[i] != -1) {
                pathCopy.push_back(i);
                collectNonRecursiveSolutions(p[i], tasks, p, dp, pathCopy, allSolutions);
            }
            if (i > 0) {
                collectNonRecursiveSolutions(i - 1, tasks, p, dp, currentPath, allSolutions);
            }
            return;
        }
        else {
            i = i - 1;
        }
    }

    vector<int> sortedPath = currentPath;
    sort(sortedPath.begin(), sortedPath.end());
    allSolutions.push_back(sortedPath);
}

void findAllMaxCardinalitySets(int i, const vector<Task>& tasks, const vector<int>& p, const vector<int>& maxCount, vector<int>& currentPath, vector<vector<int>>& allSolutions) {
    if (i < 0) {
        vector<int> sortedPath = currentPath;
        sort(sortedPath.begin(), sortedPath.end());
        allSolutions.push_back(sortedPath);
        return;
    }

    int includeCount = 1 + (p[i] != -1 ? maxCount[p[i]] : 0);
    int excludeCount = (i > 0) ? maxCount[i - 1] : 0;

    if (includeCount > excludeCount) {
        currentPath.push_back(i);
        findAllMaxCardinalitySets(p[i], tasks, p, maxCount, currentPath, allSolutions);
        currentPath.pop_back();
    }
    else if (includeCount == excludeCount) {
        if (p[i] != -1) {
            currentPath.push_back(i);
            findAllMaxCardinalitySets(p[i], tasks, p, maxCount, currentPath, allSolutions);
            currentPath.pop_back();
        }
        if (i > 0) {
            findAllMaxCardinalitySets(i - 1, tasks, p, maxCount, currentPath, allSolutions);
        }
    }
    else if (i > 0) {
        findAllMaxCardinalitySets(i - 1, tasks, p, maxCount, currentPath, allSolutions);
    }
}

int main() {
    int n;
    cout << "=== EARNING MAXIMIZATION & SCHEDULING SYSTEM ===" << endl;
    cout << "Enter the total number (n) of all paid tasks: ";
    if (!(cin >> n) || n <= 0) {
        cerr << "Invalid number of tasks." << endl;
        return 1;
    }
    vector<Task> tasks(n);
    for (int i = 0; i < n; ++i) {
        tasks[i].id = i + 1;
        cout << "\nTask " << tasks[i].id << ":" << endl;
        cout << " Enter value (earning): ";
        cin >> tasks[i].value;
        cout << " Enter start time: ";
        cin >> tasks[i].start;
        cout << " Enter end time: ";
        cin >> tasks[i].end;
    }
    sort(tasks.begin(), tasks.end(), compareTasksByEnd);

    cout << "\n--------------------------------------------------" << endl;
    cout << "CHART OF TASKS (Sorted by End Time Ascending):" << endl;
    cout << "--------------------------------------------------" << endl;
    for (int i = 0; i < n; ++i) {
        cout << setw(10) << tasks[i].id << setw(10) << tasks[i].start << setw(10) << tasks[i].end << setw(10) << tasks[i].value << endl;
    }
    cout << "--------------------------------------------------\n" << endl;
    
    vector<int> p(n);
    for (int i = 0; i < n; ++i) {
        p[i] = binarySearchLatestNonConflicting(tasks, i);
    }

    auto startBF = chrono::high_resolution_clock::now();
    int maxEarningBF = 0;
    vector<vector<int>> bfSubsetsRaw;
    vector<int> currentSub;
    bruteForceHelper(tasks, 0, currentSub, 0, maxEarningBF, bfSubsetsRaw);
    auto endBF = chrono::high_resolution_clock::now();
    chrono::duration<double, milli> elapsedBF = endBF - startBF;

    set<string> uniqueBFStrings;
    vector<vector<int>> uniqueBFSolutions;
    for (const auto& indices : bfSubsetsRaw) {
        vector<int> originalIds;
        for (int idx : indices) originalIds.push_back(tasks[idx].id);
        sort(originalIds.begin(), originalIds.end());
        string repr = "";
        for (size_t k = 0; k < originalIds.size(); ++k) {
            repr += "Task_" + to_string(originalIds[k]) + (k + 1 < originalIds.size() ? "->" : "");
        }
        if (uniqueBFStrings.insert(repr).second && !originalIds.empty()) {
            uniqueBFSolutions.push_back(originalIds);
        }
    }

    auto startRecDP = chrono::high_resolution_clock::now();
    vector<int> memo(n, -1);
    int maxEarningRec = solveRecursiveMemo(n - 1, tasks, p, memo);
    vector<vector<int>> recRawSolutions;
    vector<int> pathRec;
    collectRecursiveSolutions(n - 1, tasks, p, memo, pathRec, recRawSolutions);
    auto endRecDP = chrono::high_resolution_clock::now();
    chrono::duration<double, milli> elapsedRecDP = endRecDP - startRecDP;

    set<string> uniqueRecStrings;
    vector<vector<int>> uniqueRecSolutions;
    for (const auto& indices : recRawSolutions) {
        vector<int> originalIds;
        for (int idx : indices) originalIds.push_back(tasks[idx].id);
        sort(originalIds.begin(), originalIds.end());
        string repr = "";
        for (size_t k = 0; k < originalIds.size(); ++k) {
            repr += "Task_" + to_string(originalIds[k]) + (k + 1 < originalIds.size() ? "->" : "");
        }
        if (uniqueRecStrings.insert(repr).second && !originalIds.empty()) {
            uniqueRecSolutions.push_back(originalIds);
        }
    }
    auto startNonRecDP = chrono::high_resolution_clock::now();
    vector<int> dp(n, 0);
    for (int i = 0; i < n; ++i) {
        int includeVal = tasks[i].value + (p[i] != -1 ? dp[p[i]] : 0);
        int excludeVal = (i > 0) ? dp[i - 1] : 0;
        dp[i] = max(includeVal, excludeVal);
    }
    vector<vector<int>> nonRecRawSolutions;
    vector<int> pathNonRec;
    collectNonRecursiveSolutions(n - 1, tasks, p, dp, pathNonRec, nonRecRawSolutions);
    auto endNonRecDP = chrono::high_resolution_clock::now();
    chrono::duration<double, milli> elapsedNonRecDP = endNonRecDP - startNonRecDP;

    set<string> uniqueNonRecStrings;
    vector<vector<int>> uniqueNonRecSolutions;
    for (const auto& indices : nonRecRawSolutions) {
        vector<int> originalIds;
        for (int idx : indices) originalIds.push_back(tasks[idx].id);
        sort(originalIds.begin(), originalIds.end());
        string repr = "";
        for (size_t k = 0; k < originalIds.size(); ++k) {
            repr += "Task_" + to_string(originalIds[k]) + (k + 1 < originalIds.size() ? "->" : "");
        }
        if (uniqueNonRecStrings.insert(repr).second && !originalIds.empty()) {
            uniqueNonRecSolutions.push_back(originalIds);
        }
    }
    cout << "The time elapsed in the brute-force algorithm is " << fixed << setprecision(4) << elapsedBF.count() << " milliseconds." << endl;
    cout << "The time elapsed in the recursive DP algorithm is " << fixed << setprecision(4) << elapsedRecDP.count() << " milliseconds." << endl;
    cout << "The time elapsed in the non-recursive DP algorithm is " << fixed << setprecision(4) << elapsedNonRecDP.count() << " milliseconds." << endl;
    cout << endl;

    for (const auto& sol : uniqueNonRecSolutions) {
        for (size_t k = 0; k < sol.size(); ++k) {
            cout << "Task_" << sol[k] << (k + 1 < sol.size() ? "->" : "");
        }
        cout << ", with total earning of " << dp[n - 1] << "." << endl;
    }
    vector<int> maxCount(n, 0);
    for (int i = 0; i < n; ++i) {
        int includeCount = 1 + (p[i] != -1 ? maxCount[p[i]] : 0);
        int excludeCount = (i > 0) ? maxCount[i - 1] : 0;
        maxCount[i] = max(includeCount, excludeCount);
    }
    vector<vector<int>> maxCardRaw;
    vector<int> pathCard;
    findAllMaxCardinalitySets(n - 1, tasks, p, maxCount, pathCard, maxCardRaw);

    set<string> uniqueCardStrings;
    vector<vector<int>> uniqueCardSolutions;
    for (const auto& indices : maxCardRaw) {
        vector<int> originalIds;
        for (int idx : indices) originalIds.push_back(tasks[idx].id);
        sort(originalIds.begin(), originalIds.end());
        string repr = "";
        for (size_t k = 0; k < originalIds.size(); ++k) {
            repr += "Task_" + to_string(originalIds[k]) + (k + 1 < originalIds.size() ? "->" : "");
        }
        if (uniqueCardStrings.insert(repr).second && !originalIds.empty()) {
            uniqueCardSolutions.push_back(originalIds);
        }
    }
    cout << "\nThere are " << uniqueCardSolutions.size() << " options to select different sets of tasks." << endl;
    int optionIdx = 1;
    for (const auto& sol : uniqueCardSolutions) {
        int totalEarnOpt = 0;
        for (int idVal : sol) {
            for (const auto& t : tasks) {
                if (t.id == idVal) totalEarnOpt += t.value;
            }
        }
        cout << "Option " << optionIdx++ << ": ";
        for (size_t k = 0; k < sol.size(); ++k) {
            cout << "Task_" << sol[k] << (k + 1 < sol.size() ? "->" : "");
        }
        cout << ", with a total earning of " << totalEarnOpt << "." << endl;
    }
    return 0;
}