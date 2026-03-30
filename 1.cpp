#include <iostream>
#include <time.h>
#include <stdlib.h>
using namespace std;
const int maxn = 2048;
double* sum; 
double get_time() 
{
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return ts.tv_sec + ts.tv_nsec * 1e-9;
}
void f1(int n, double a[], double b[][maxn])
{
    for (int i = 0; i < n; i++) 
    {
        sum[i] = 0;
        for (int j = 0; j < n; j++) 
        {
            sum[i] = b[j][i] * a[j] + sum[i];
        }
    }
}
void f2(int n, double a[], double b[][maxn])
{
    for (int i = 0; i < n; i++) 
    {
        sum[i] = 0;
    }
    for (int j = 0; j < n; j++) 
    {
        for (int i = 0; i < n; i++) 
        {
            sum[i] = b[j][i] * a[j] + sum[i];
        }
    }
} 

int main()
{
    const int n = 2048; 
    const int RUN = 100;  
    double* a = (double*)malloc(n * sizeof(double));
    double (*b)[maxn] = (double (*)[maxn])malloc(n * sizeof(double[maxn]));
    sum = (double*)malloc(n * sizeof(double));
    for(int i=0; i<n; i++)
    {
        a[i] = i + 1.0;
        for(int j=0; j<n; j++)
        {
            b[i][j] = i + j + 1.0;
        }
    }
    double t1 = get_time();
    for(int k=0; k<RUN; k++)
        f1(n, a, b);
    double t2 = get_time();
    double t3 = get_time();
    for(int k=0; k<RUN; k++)
        f2(n, a, b);
    double t4 = get_time();
    cout << "f1：" << (t2-t1)/RUN << " s" << endl;
    cout << "f2：" << (t4-t3)/RUN << " s" << endl;
    free(a);
    free(b);
    free(sum);

    return 0;
}
