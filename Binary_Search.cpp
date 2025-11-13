#include <iostream>
using namespace std;

int binarySearch(int arr[], int num, int target)
{
    int low = 0;
    int high = num - 1;

    while (low <= high)
    {
        int mid = low + (high - low) / 2;

        if (arr[mid] == target)
        {
            return mid;
        }
        else if (arr[mid] < target)
        {
            low = mid + 1;
        }
        else
        {
            high = mid - 1;
        }
    }

    return -1;
}

int main()
{
    int num ;

    cout << "Enter the total number of student:" << endl;
    cin >> num;

    int arr[num];
    cout<<"enter the roll number of student";

    for (int i = 0; i < num; i++)
    {
        cin >> arr[i];
    }

     int target;
    cout << "Enter the roll number of studet to find:" << endl;
    cin >> target;
     int result;
    result = binarySearch(arr, num, target);
   
    if (result!=-1)
    {
        cout<<"Student Attended The Training Program"<<endl;
    }

    else{
        cout<<"Student did not Attended The Trainig Program"<<endl;
    }
    

    return 0;
}