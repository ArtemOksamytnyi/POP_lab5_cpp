#include <iostream>
#include <climits>
#include <omp.h>
using namespace std;

const int ROWS = 10000;
const int COLS = 10000;
int arr[ROWS][COLS];

void init_arr();
long long calc_total_sum(int num_threads);
void find_min_row_sum(int num_threads, int& min_row, long long& min_sum);

int main() 
{
    init_arr();
    omp_set_max_active_levels(2);
    double t1 = omp_get_wtime();

    long long sums[5];
    int min_rows[5];
    long long min_sums[5];

    #pragma omp parallel sections
    {
        #pragma omp section
        {
            sums[0] = calc_total_sum(1);
            sums[1] = calc_total_sum(2);
            sums[2] = calc_total_sum(4);
            sums[3] = calc_total_sum(8);
            sums[4] = calc_total_sum(16);
        }
        #pragma omp section
        {
            find_min_row_sum(1,  min_rows[0], min_sums[0]);
            find_min_row_sum(2,  min_rows[1], min_sums[1]);
            find_min_row_sum(4,  min_rows[2], min_sums[2]);
            find_min_row_sum(8,  min_rows[3], min_sums[3]);
            find_min_row_sum(16, min_rows[4], min_sums[4]);
        }
    }

    double t2 = omp_get_wtime();

    cout << "\n--- Сума всіх елементів ---" << endl;
    cout << "sum 1  = " << sums[0] << endl;
    cout << "sum 2  = " << sums[1] << endl;
    cout << "sum 4  = " << sums[2] << endl;
    cout << "sum 8  = " << sums[3] << endl;
    cout << "sum 16 = " << sums[4] << endl;

    cout << "\n--- Рядок з мінімальною сумою ---" << endl;
    cout << "min_row 1  = " << min_rows[0] << ", sum = " << min_sums[0] << endl;
    cout << "min_row 2  = " << min_rows[1] << ", sum = " << min_sums[1] << endl;
    cout << "min_row 4  = " << min_rows[2] << ", sum = " << min_sums[2] << endl;
    cout << "min_row 8  = " << min_rows[3] << ", sum = " << min_sums[3] << endl;
    cout << "min_row 16 = " << min_rows[4] << ", sum = " << min_sums[4] << endl;

    cout << "\nTotal time - " << t2 - t1 << " seconds" << endl;
    return 0;
}

void init_arr() 
{
    for (int i = 0; i < ROWS; i++)
        for (int j = 0; j < COLS; j++)
            arr[i][j] = (i + j) % 100 + 1;
    for (int j = 0; j < COLS; j++)
        arr[7777][j] = -999;
}

long long calc_total_sum(int num_threads) 
{
    long long sum = 0;
    double t1 = omp_get_wtime();

    #pragma omp parallel for reduction(+:sum) num_threads(num_threads)
    for (int i = 0; i < ROWS; i++)
        for (int j = 0; j < COLS; j++)
            sum += arr[i][j];

    double t2 = omp_get_wtime();
    cout << "sum " << num_threads << " threads worked - " << t2 - t1 << " seconds" << endl;
    return sum;
}

void find_min_row_sum(int num_threads, int& min_row, long long& min_sum) 
{
    min_row = 0;
    min_sum = LLONG_MAX;
    double t1 = omp_get_wtime();

    #pragma omp parallel for num_threads(num_threads)
    for (int i = 0; i < ROWS; i++) 
    {
        long long row_sum = 0;
        for (int j = 0; j < COLS; j++)
            row_sum += arr[i][j];

        if (row_sum < min_sum) 
        {
        #pragma omp critical
            if (row_sum < min_sum) 
            {
                min_sum = row_sum;
                min_row = i;
            }
        }
    }

    double t2 = omp_get_wtime();
    cout << "min_row " << num_threads << " threads worked - " << t2 - t1 << " seconds" << endl;
}