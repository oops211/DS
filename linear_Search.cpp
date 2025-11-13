#include <iostream>
using namespace std;

void LinearSearch(int arr[], int Target, int num) {
    bool found = false;

    for (int i = 0; i < num; i++) {
        if (arr[i] == Target) {
            found = true;
            break; // stop loop once found
        }
    }

    if (found)
        cout << "Student attended the training program" << endl;
    else
        cout << "Student did not attend the training program" << endl;
}


int main()
{
    int Target,num;
    
    cout << "Enter number of student:" << endl;
    cin >> num;

    int arr[num];

    for (int i = 0; i < num; i++)
    {
        cin >> arr[i];
    }

    cout << "Enter the taget to check student:" << endl;
    cin >> Target;

    LinearSearch(arr, Target, num);

    return 0;
}