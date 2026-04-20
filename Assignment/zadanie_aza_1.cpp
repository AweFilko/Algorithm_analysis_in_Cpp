#include <vector>
#include <iostream>
#include <algorithm>

void schedule(std::vector<int> deadline,  std::vector<int> &payments );
void sort_jobs(std::vector<int> & payments, std::vector<int>& jobs,std::vector<int>& deadline );


int main() {
    std::vector<int> payments = {40, 15, 60, 20, 10, 45, 55};
    std::vector<int> jobs = {1, 2, 3, 4, 5, 6, 7};
    std::vector<int> deadline = {2, 4, 3, 2, 3, 1, 1};

    sort_jobs(payments, jobs, deadline);
    schedule(deadline, payments);

    return 0;
}
void schedule(std::vector<int> deadline, std::vector<int> & payments) // number of inputs n
{
    int r = 0, sum = 0;
    for (int j: deadline){  // 1 traverse of the array  →  O(n)
        if (j < (r + 1)){
            r++;
            continue;
        }
        else{
            sum += payments[r];
            r++;
        }
    } 
    std::cout << "fin "  << sum << '\n';


}

void sort_jobs(std::vector<int>& payments, std::vector<int>& jobs, std::vector<int>& deadline) // Bubble sort O(n^2)
{
    int n = payments.size();

    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            if (payments[i] < payments[j]) {
                int tempPay = payments[i];
                payments[i] = payments[j];
                payments[j] = tempPay;

                int tempJob = jobs[i];
                jobs[i] = jobs[j];
                jobs[j] = tempJob;

                int tempdead = deadline[i];
                deadline[i] = deadline[j];
                deadline[j] = tempdead;
            }
        }
    }
}
