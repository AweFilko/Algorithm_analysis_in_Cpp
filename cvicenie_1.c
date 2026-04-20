#include <stdio.h>
#include <time.h>

int secondFunction(const int n){
    int sum = 0;
    int op1 = 0; 
    for(int i = 1; i < n; i*=2){
        op1+=2;       
        for(int j = n; j > 0; j/=2){   
            op1+=2; 
            for(int k = j; k<n; k+=2){  
                sum += 2*j;
                op1 += 3;
            }
        }
    }
    op1+=1;
    printf("n = %d -> operations1 = %d\n", n, op1);
    return sum; 
}

int main(){
    int inputs[] = {1, 10, 100, 1000, 10000, 100000};

    for(int i = 0; i < 6; i++){
        int n = inputs[i];
        clock_t start = clock();   

        int result = secondFunction(n);

        clock_t end = clock();     
        double time_taken = (double)(end - start)* 1000.0/ CLOCKS_PER_SEC;

        printf("res = %d, Time = %f ms\n\n", result, time_taken);
    }
    return 0;
}
