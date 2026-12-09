#include <iostream>
#include <vector>
#include <string>
#include <sstream>
#include <iomanip>
#include <deque>
#include <algorithm>
using namespace std;

// Information about one process.
struct Process {
    char name;
    int arrival;
    int service;
    int priority;
};

// One scheduling policy, with its parameter if it has one.
struct Policy {
    int id;
    int parameter;
};

// The result of running one scheduling policy.
struct Result {
    vector<vector<char> > timeline;
    vector<int> finish;
};

// Remove spaces from the beginning and end of a string.
string trim(string text) {
    while (!text.empty() && (text[0] == ' ' || text[0] == '\t')) {
        text.erase(0, 1);
    }
    while (!text.empty() && (text[text.size() - 1] == ' ' || text[text.size() - 1] == '\t' || text[text.size() - 1] == '\r')) {
        text.erase(text.size() - 1, 1);
    }
    return text;
}

// Mark the processes that are ready but are not running.
void markWaiting(Result &result, const vector<Process> &processes,
                 const vector<int> &remaining, int time, int running) {
    int i;
    for (i = 0; i < (int)processes.size(); i++) {
        if (processes[i].arrival <= time && remaining[i] > 0 && i != running) {
            result.timeline[i][time] = '.';
        }
    }
}

// Algorithms 1 and 2: FCFS and Round Robin.
void runFCFSandRR(const Policy &policy, const vector<Process> &processes,
                  Result &result, int endTime) {
    int n = (int)processes.size();
    vector<int> remaining(n);
    vector<bool> arrived(n, false);
    deque<int> ready;
    int time = 0;
    int running = -1;
    int quantumUsed = 0;
    int waitingToReturn = -1;
    int i;

    for (i = 0; i < n; i++) remaining[i] = processes[i].service;

    while (time < endTime) {
        // Add newly arrived processes to the ready queue.
        for (i = 0; i < n; i++) {
            if (!arrived[i] && processes[i].arrival <= time) {
                ready.push_back(i);
                arrived[i] = true;
            }
        }

        // Put a process back after its Round Robin turn ends.
        if (waitingToReturn != -1) {
            ready.push_back(waitingToReturn);
            waitingToReturn = -1;
        }

        // If the CPU is free, take the first process from the queue.
        if (running == -1 && !ready.empty()) {
            running = ready.front();
            ready.pop_front();
            quantumUsed = 0;
        }

        markWaiting(result, processes, remaining, time, running);

        if (running != -1) {
            result.timeline[running][time] = '*';
            remaining[running]--;
            quantumUsed++;

            if (remaining[running] == 0) {
                result.finish[running] = time + 1;
                running = -1;
            } else if (policy.id == 2 && quantumUsed == policy.parameter) {
                waitingToReturn = running;
                running = -1;
            }
        }
        time++;
    }
}

// Algorithms 3, 4 and 5: SPN, SRT and HRRN.
void runSPNSRTHRRN(const Policy &policy, const vector<Process> &processes,
                   Result &result, int endTime) {
    int n = (int)processes.size();
    vector<int> remaining(n);
    int running = -1;
    int time, i;

    for (i = 0; i < n; i++) remaining[i] = processes[i].service;

    for (time = 0; time < endTime; time++) {
        // SPN and HRRN keep the current process until it finishes.
        // SRT chooses again every time unit.
        if (running == -1 || policy.id == 4) {
            int best = -1;
            double bestValue = 0;

            for (i = 0; i < n; i++) {
                if (processes[i].arrival <= time && remaining[i] > 0) {
                    double value = 0;

                    if (policy.id == 3) {
                        // SPN: choose the shortest original service time.
                        value = processes[i].service;
                        if (best == -1 || value < bestValue) {
                            best = i;
                            bestValue = value;
                        }
                    } else if (policy.id == 4) {
                        // SRT: choose the shortest remaining service time.
                        value = remaining[i];
                        if (best == -1 || value < bestValue) {
                            best = i;
                            bestValue = value;
                        }
                    } else {
                        // HRRN: choose the highest response ratio.
                        value = (double)(time - processes[i].arrival + processes[i].service)
                                / processes[i].service;
                        if (best == -1 || value > bestValue) {
                            best = i;
                            bestValue = value;
                        }
                    }
                }
            }
            running = best;
        }

        markWaiting(result, processes, remaining, time, running);

        if (running != -1) {
            result.timeline[running][time] = '*';
            remaining[running]--;
            if (remaining[running] == 0) {
                result.finish[running] = time + 1;
                running = -1;
            }
        }
    }
}

// Algorithms 6 and 7: FB-1 and FB-2i.
void runFeedback(const Policy &policy, const vector<Process> &processes,
                 Result &result, int endTime) {
    int n = (int)processes.size();
    vector<int> remaining(n);
    vector<int> usedBefore(n, 0);
    vector<deque<int> > queues(64);
    vector<bool> arrived(n, false);
    int running = -1;
    int currentLevel = 0;
    int usedQuantum = 0;
    int time, i;

    for (i = 0; i < n; i++) remaining[i] = processes[i].service;

    for (time = 0; time < endTime; time++) {
        // Every new process starts in the highest-priority queue.
        for (i = 0; i < n; i++) {
            if (!arrived[i] && processes[i].arrival <= time) {
                queues[0].push_back(i);
                arrived[i] = true;
            }
        }

        // Find the first non-empty queue (the highest priority queue).
        int highestQueue = -1;
        for (i = 0; i < (int)queues.size(); i++) {
            if (!queues[i].empty()) {
                highestQueue = i;
                break;
            }
        }

        // A process in a lower queue is interrupted by a higher queue.
        if (running != -1 && highestQueue != -1 && highestQueue < currentLevel) {
            queues[currentLevel].push_front(running);
            running = -1;
        }

        // Select a process if the CPU is free.
        if (running == -1) {
            for (i = 0; i < (int)queues.size(); i++) {
                if (!queues[i].empty()) {
                    running = queues[i].front();
                    queues[i].pop_front();
                    currentLevel = i;
                    usedQuantum = usedBefore[running];
                    break;
                }
            }
        }

        markWaiting(result, processes, remaining, time, running);

        if (running != -1) {
            result.timeline[running][time] = '*';
            remaining[running]--;
            usedQuantum++;
            usedBefore[running] = usedQuantum;

            if (remaining[running] == 0) {
                result.finish[running] = time + 1;
                usedBefore[running] = 0;
                running = -1;
                usedQuantum = 0;
            } else {
                int quantum = 1;
                if (policy.id == 7) {
                    // FB-2i uses 1, 2, 4, 8, ... time units.
                    for (i = 0; i < currentLevel && i < 20; i++) quantum = quantum * 2;
                }

                if (usedQuantum == quantum) {
                    int nextQueue = currentLevel + 1;
                    if (nextQueue > 63) nextQueue = 63;
                    queues[nextQueue].push_back(running);
                    usedBefore[running] = 0;
                    running = -1;
                    usedQuantum = 0;
                }
            }
        }
    }
}

// Algorithm 8: Aging.
void runAging(const vector<Process> &processes, Result &result, int endTime) {
    int n = (int)processes.size();
    vector<int> priority(n);
    vector<int> remaining(n, endTime + 1);
    int running = -1;
    int time;
    int i;

    for (i = 0; i < n; i++) priority[i] = processes[i].priority;

    for (time = 0; time < endTime; time++) {
        // The previous running process returns to its original priority.
        if (running != -1) priority[running] = processes[running].priority;

        // Increase the priority of every ready process except the current one.
        for (i = 0; i < n; i++) {
            if (processes[i].arrival <= time && i != running) priority[i]++;
        }

        // Choose the eligible process with the highest priority.
        int best = -1;
        for (i = 0; i < n; i++) {
            if (processes[i].arrival <= time) {
                if (best == -1 || priority[i] > priority[best]) best = i;
            }
        }

        running = best;
        for (i = 0; i < n; i++) {
            if (processes[i].arrival <= time && i != running) {
                result.timeline[i][time] = '.';
            }
        }
        if (running != -1) result.timeline[running][time] = '*';
    }
}

// Run the selected algorithm and return its timeline and finish times.
Result simulate(const Policy &policy, const vector<Process> &processes, int endTime) {
    Result result;
    int n = (int)processes.size();
    result.timeline.resize(n, vector<char>(endTime, ' '));
    result.finish.resize(n, -1);

    if (policy.id == 1 || policy.id == 2) {
        runFCFSandRR(policy, processes, result, endTime);
    } else if (policy.id == 3 || policy.id == 4 || policy.id == 5) {
        runSPNSRTHRRN(policy, processes, result, endTime);
    } else if (policy.id == 6 || policy.id == 7) {
        runFeedback(policy, processes, result, endTime);
    } else if (policy.id == 8) {
        runAging(processes, result, endTime);
    }
    return result;
}

// Return the name of the scheduling algorithm.
string policyName(const Policy &policy) {
    if (policy.id == 1) return "FCFS";
    if (policy.id == 2) return "RR-" + to_string(policy.parameter);
    if (policy.id == 3) return "SPN";
    if (policy.id == 4) return "SRT";
    if (policy.id == 5) return "HRRN";
    if (policy.id == 6) return "FB-1";
    if (policy.id == 7) return "FB-2i";
    if (policy.id == 8) return "Aging";
    return "";
}

// Print the timeline when the input mode is trace.
void printTrace(const Policy &policy, const vector<Process> &processes,
                const Result &result, int endTime) {
    cout << left << setw(5) << policyName(policy) << " ";
    int time;
    for (time = 0; time <= endTime; time++) cout << time % 10 << " ";
    cout << "\n" << string(48, '-') << "\n";

    int i;
    for (i = 0; i < (int)processes.size(); i++) {
        cout << processes[i].name << "     ";
        for (time = 0; time < endTime; time++) {
            cout << "|" << result.timeline[i][time];
        }
        cout << "| \n";
    }
    cout << string(48, '-') << "\n\n";
}

// Print a value centered inside a column of width 5.
string centerValue(string value) {
    if ((int)value.size() >= 5) return value.substr(0, 5);
    int spaces = 5 - (int)value.size();
    int leftSpaces = spaces / 2;
    return string(leftSpaces, ' ') + value + string(spaces - leftSpaces, ' ');
}

// Print a value aligned to the right inside a column of width 5.
string rightValue(string value) {
    if ((int)value.size() >= 5) return value;
    return string(5 - (int)value.size(), ' ') + value;
}

// Print one row in the statistics table.
void printStatsRow(string title, const vector<string> &values, string ending) {
    cout << left << setw(11) << title << "|";
    int i;
    for (i = 0; i < (int)values.size(); i++) cout << values[i] << "|";
    cout << ending << "\n";
}

// Print process statistics when the input mode is stats.
void printStats(const Policy &policy, const vector<Process> &processes, const Result &result) {
    cout << policyName(policy) << "\n";

    vector<string> names, arrivals, services, finishes, turnarounds, normalized;
    double totalTurnaround = 0;
    double totalNormalized = 0;
    int finishedCount = 0;
    int i;

    for (i = 0; i < (int)processes.size(); i++) {
        names.push_back(centerValue(string(1, processes[i].name)));
        arrivals.push_back(centerValue(to_string(processes[i].arrival)));
        services.push_back(centerValue(to_string(processes[i].service)));

        if (result.finish[i] != -1) {
            int turnaround = result.finish[i] - processes[i].arrival;
            double normalTurnaround = (double)turnaround / processes[i].service;
            ostringstream number;
            number << fixed << setprecision(2) << normalTurnaround;

            finishes.push_back(centerValue(to_string(result.finish[i])));
            turnarounds.push_back(centerValue(to_string(turnaround)));
            normalized.push_back(rightValue(number.str()));
            totalTurnaround += turnaround;
            totalNormalized += normalTurnaround;
            finishedCount++;
        } else {
            finishes.push_back(centerValue("-"));
            turnarounds.push_back(centerValue("-"));
            normalized.push_back(rightValue("-"));
        }
    }

    double meanTurnaround = 0;
    double meanNormalized = 0;
    if (finishedCount > 0) {
        meanTurnaround = totalTurnaround / finishedCount;
        meanNormalized = totalNormalized / finishedCount;
    }

    ostringstream firstMean, secondMean;
    firstMean << fixed << setprecision(2) << meanTurnaround;
    secondMean << fixed << setprecision(2) << meanNormalized;

    printStatsRow("Process", names, "");
    printStatsRow("Arrival", arrivals, "");
    printStatsRow("Service", services, " Mean|");
    printStatsRow("Finish", finishes, "-----|");
    printStatsRow("Turnaround", turnarounds, rightValue(firstMean.str()) + "|");
    printStatsRow("NormTurn", normalized, rightValue(secondMean.str()) + "|");
    cout << "\n";
}

int main() {
    string mode;
    string policyLine;
    getline(cin, mode);
    getline(cin, policyLine);
    mode = trim(mode);

    // Read the list of requested scheduling algorithms.
    vector<Policy> policies;
    stringstream policyStream(policyLine);
    string item;
    while (getline(policyStream, item, ',')) {
        item = trim(item);
        if (item.empty()) continue;

        stringstream itemStream(item);
        string idText, parameterText;
        getline(itemStream, idText, '-');
        int id = stoi(trim(idText));
        int parameter = 1;
        if (getline(itemStream, parameterText, '-')) parameter = stoi(trim(parameterText));

        Policy policy;
        policy.id = id;
        policy.parameter = parameter;
        policies.push_back(policy);
    }

    // Read the simulation end time and number of processes.
    int endTime, processCount;
    cin >> endTime >> processCount;

    // Read each process: name, arrival time, service time / priority.
    vector<Process> processes(processCount);
    int i;
    for (i = 0; i < processCount; i++) {
        string line;
        cin >> line;
        stringstream processStream(line);
        string name, arrival, service;
        getline(processStream, name, ',');
        getline(processStream, arrival, ',');
        getline(processStream, service, ',');

        processes[i].name = trim(name)[0];
        processes[i].arrival = stoi(trim(arrival));
        processes[i].service = stoi(trim(service));
        processes[i].priority = processes[i].service;
    }

    // Run and print every requested scheduling algorithm.
    for (i = 0; i < (int)policies.size(); i++) {
        Result result = simulate(policies[i], processes, endTime);
        if (mode == "trace") {
            printTrace(policies[i], processes, result, endTime);
        } else {
            printStats(policies[i], processes, result);
        }
    }

    return 0;
}
