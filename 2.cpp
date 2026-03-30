#include <iostream>
#include <time.h>
#include <stdlib.h>
using namespace std;

double get_time() 
{
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return ts.tv_sec + ts.tv_nsec * 1e-9;
}

double f1(int n, double *a)
{
    double sum = 0;
    for(int i = 0; i < n; i++)
    {
        sum = a[i]+sum;
    }
    return sum;
} 

double f2(int n, double *a)
{
    double s1 = 0, s2 = 0;
    int i;
    for (i = 0; i < n-1; i += 2) 
    {
        s1 = a[i]+s1;
        s2 = a[i+1]+s2;
    }
    if (i < n) 
	{
		s1 = a[i]+s1;
	}
    return s1 + s2;
}

double f4(int n, double *a)
{
    double s1 = 0, s2 = 0, s3 = 0, s4 = 0;
    int i;
    for (i = 0; i < n-3; i += 4) 
    {
        s1 = a[i]+s1;
        s2 = a[i+1]+s2;
        s3 = a[i+2]+s3;
        s4 = a[i+3]+s4;
    }
    if (i < n) s1 = a[i]+s1;
    if (i+1 < n) s2 = a[i+1]+s2;
    if (i+2 < n) s3 = a[i+2]+s3;
    return s1 + s2 + s3 + s4;
}

double f8(int n, double *a)
{
    double s1 = 0, s2 = 0, s3 = 0, s4 = 0, s5 = 0, s6 = 0, s7 = 0, s8 = 0;
    int i;
    for (i = 0; i < n-7; i += 8) 
    {
        s1 = a[i]+s1;
        s2 = a[i+1]+s2;
        s3 = a[i+2]+s3;
        s4 = a[i+3]+s4;
        s5 = a[i+4]+s5;
        s6 = a[i+5]+s6;
        s7 = a[i+6]+s7;
        s8 = a[i+7]+s8;
    }
    if (i < n) s1 = a[i]+s1;
    if (i+1 < n) s2 = a[i+1]+s2;
    if (i+2 < n) s3 = a[i+2]+s3;
    if (i+3 < n) s4 = a[i+3]+s3;
    if (i+4 < n) s5 = a[i+4]+s4;
    if (i+5 < n) s6 = a[i+5]+s5;
    if (i+6 < n) s7 = a[i+6]+s6;
    return s1 + s2 + s3 + s4 + s5 + s6 + s7 + s8;
}

int main()
{
    int n1 = 2 << 20;
    int run = 10;
    double* a1 = (double*)malloc(n1 * sizeof(double));
  	for (int i = 0; i < n1; i++)
	{
		a1[i] = (double)rand();
	}

    double t1 = get_time();
    double res1 = 0;
    for(int k1 = 0; k1 < run; k1++)
    {
        res1 = f1(n1, a1);
    }
    double t2 = get_time();
    double time1 = (t2-t1)/run;

    double t3 = get_time();
    double res2 = 0;
    for(int k1 = 0; k1 < run; k1++)
    {
        res2 = f2(n1, a1);
    }
    double t4 = get_time();
    double time2 = (t4-t3)/run;

    double t5 = get_time();
    double res4 = 0;
    for(int k1 = 0; k1 < run; k1++)
    {
        res4 = f4(n1, a1);
    }
    double t6 = get_time();
    double time4 = (t6-t5)/run;

    double t7 = get_time();
    double res8 = 0;
    for(int k1 = 0; k1 < run; k1++)
    {
        res8 = f8(n1, a1);
    }
    double t8 = get_time();
    double time8 = (t8-t7)/run;

    double speedup2 = time1 / time2;
    double speedup4 = time1 / time4;
    double speedup8 = time1 / time8;

    printf("f1: %.6f s, res=%.1f\n", time1, res1);
    printf("f2: %.6f s, res=%.1f, speedup = %.4f\n", time2, res2, speedup2);
    printf("f4: %.6f s, res=%.1f, speedup = %.4f\n", time4, res4, speedup4);
    printf("f8: %.6f s, res=%.1f, speedup = %.4f\n", time8, res8, speedup8);

    free(a1);
    return 0;
}
