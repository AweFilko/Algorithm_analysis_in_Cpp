#include <vector>
#include <iostream>
#include <algorithm>
using namespace std;

class DJset {
public:
    vector<int> parent;

    DJset(int n) {
        parent.resize(n+1);
        for (int i = 0; i <= n; i++) {
            parent[i] = i;
        }
    }

    int find(int x) {
        if (parent[x] != x) {
            parent[x] = find(parent[x]); 
        }
        return parent[x];
    }

    void unia(int x, int y) {
        parent[find(x)] = find(y); 
    }
};

void schedule(std::vector<int> deadline, std::vector<int> &payments);
void sort_jobs(std::vector<int>& payments, std::vector<int>& jobs, std::vector<int>& deadline);


int main() {
    vector<int> payments = {40, 15, 60, 20, 10, 45, 55};
    vector<int> jobs = {1, 2, 3, 4, 5, 6, 7};
    vector<int> deadline = {2, 4, 3, 2, 3, 1, 1};

    sort_jobs(payments, jobs, deadline);
    schedule(deadline, payments);

    return 0;
}

void schedule(std::vector<int> deadline, std::vector<int>& payments) // O(n) 
{
    int sum = 0;
    int n = deadline.size();
    int m = *max_element(deadline.begin(), deadline.end());

    DJset dj(m);
    
    for (int i = 0; i < n; i++) {
        int r = dj.find(deadline[i]);
        if (r > 0) {
            dj.unia(r, r-1);  
            sum += payments[i];
        }
    } 
    std::cout << "fin " << sum << '\n';
}

void sort_jobs(std::vector<int>& payments, std::vector<int>& jobs, std::vector<int>& deadline) // O(n^2)
{
    int n = payments.size();

    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            if (payments[i] < payments[j]) {
                swap(payments[i], payments[j]);
                swap(jobs[i], jobs[j]);
                swap(deadline[i], deadline[j]);
            }
        }
    }
}