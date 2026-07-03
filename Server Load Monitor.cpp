#include <iostream>
using namespace std;

int comparisons= 0;

void findMinMax(int arr[], int low, int high, int result[])
{
    if (low == high)
    {
        result[0] = arr[low];
        result[1] = arr[low];
        return;
    }

    if (low==high-1)
    {
        comparisons++;
        if (arr[low]<arr[high])
        {
            result[0]=arr[low];
            result[1]=arr[high];
        }
        else
        {
            result[0]=arr[high];
            result[1]=arr[low];
        }
        return;
    }
    int mid=(low+high)/2;
    int left[2],right[2];

    findMinMax(arr,low,mid,left);
    findMinMax(arr,mid+1,high,right);


    comparisons++;
    result[0]=(left[0]<right[0])?left[0]:right[0];

    comparisons++;
    result[1] = (left[1]> right[1])? left[1] : right[1];
}

int main()
{
    int T;
    cin>>T;

    while(T--)
    {
        int n,m;
        cin >> n >> m;

        int size =n*m;
        int *arr =new int[size];

        for (int i=0;i<size; i++)
            cin >> arr[i];

        comparisons = 0;
        int result[2];
        findMinMax(arr, 0, size - 1, result);

        int minVal= result[0];
        int maxVal = result[1];

        int maxCount = 0;
        for (int i = 0; i < size; i++)
            if (arr[i] == maxVal) maxCount++;

        cout << "Peak load : "<<maxVal<<"% at "<<maxCount<<"location(s): ";
        for (int i = 0; i < size; i++)
        {
            if (arr[i] == maxVal)
                cout << "(server " << i/m +1<< ", time " << i % m + 1 << ") ";
        }
        cout << endl;

        int minCount = 0;
        for(int i= 0; i< size;i++)
            if (arr[i] == minVal) minCount++;

        cout<<"Min load : " << minVal<< "% at "<< minCount << " location(s): ";
        for(int i = 0; i <size; i++)
        {
            if(arr[i] == minVal)
            cout << "(server "<<i / m +1<< ", time " << i % m + 1 << ") ";
        }
        cout <<endl;
cout <<"Comparisons: "<<comparisons<< endl;

        delete[]arr;
    }

    return 0;
}
