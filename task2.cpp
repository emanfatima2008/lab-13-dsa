#include <iostream>
#include <string>
using namespace std;

struct Student{
    string name;
    int marks;
};

// Displaying student records
void display(Student arr[], int n)
{
    cout << "\nName\t\tMarks\n";
    cout << "------------------------\n";

    for (int i = 0; i < n; i++)
    {
        cout << arr[i].name << "\t\t" << arr[i].marks << endl;
    }
}
// Bubble Sort — descending order
void bubbleSort(Student arr[], int n){
    int comparisons = 0;
    int swaps = 0;
    for (int i = 0; i < n - 1; i++)
    {
        for (int j = 0; j < n - i - 1; j++)
        {
            comparisons++;
            if (arr[j].marks < arr[j + 1].marks)
            {
                Student temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
                swaps++;
            }
        }
}

    cout << "\n  Bubble Sort  ";
    display(arr, n);
    cout << "Comparisons: " << comparisons << endl;
    cout << "Swaps: " << swaps << endl;
}
// Selection Sort — descending order
void selectionSort(Student arr[], int n){
    int comparisons = 0;
    int swaps = 0;

    for (int i = 0; i < n - 1; i++)
    {
        int maxIndex = i;
        for (int j = i + 1; j < n; j++)
        {
            comparisons++;
            if (arr[j].marks > arr[maxIndex].marks)
            {
                maxIndex = j;
            }
        }

        if (maxIndex != i)
        {
            Student temp = arr[i];
            arr[i] = arr[maxIndex];
            arr[maxIndex] = temp;

            swaps++;
        }
    }

    cout << "\n  Selection Sort   ";
    display(arr, n);
    cout << "Comparisons: " << comparisons << endl;
    cout << "Swaps: " << swaps << endl;
}

// Insertion Sort — descending order
void insertionSort(Student arr[], int n){
    int comparisons = 0;
    int swaps = 0;
    for (int i = 1; i < n; i++)
    {
        int j = i;
        while (j > 0)
        {
            comparisons++;
            if (arr[j].marks > arr[j - 1].marks)
            {
                Student temp = arr[j];
                arr[j] = arr[j - 1];
                arr[j - 1] = temp;
                swaps++;
                j--;
            }
            else
            {
                break;
            }
        }
    }

    cout << "\n   Insertion Sort   ";
    display(arr, n);

    cout << "Comparisons: " << comparisons << endl;
    cout << "Swaps: " << swaps << endl;
}

int main(){
    int n;
    cout << "Enter number of students: ";
    cin >> n;

    Student* original = new Student[n];
    // Input student records
    for (int i = 0; i < n; i++)
    {
        cout << "\nEnter name of student " << i + 1 << ": ";
        cin >> original[i].name;
        cout << "Enter marks: ";
        cin >> original[i].marks;
    }

    // Creating three separate copies
    Student* bubble = new Student[n];
    Student* selection = new Student[n];
    Student* insertion = new Student[n];

    for (int i = 0; i < n; i++){
        bubble[i] = original[i];
        selection[i] = original[i];
        insertion[i] = original[i];
}
    // Displaying original list
    cout << "\n   Original Student List   ";
    display(original, n);

    // Applying sorting algorithms
    bubbleSort(bubble, n);
    selectionSort(selection, n);
    insertionSort(insertion, n);

    // Conclusion
    cout << "\n     Conclusion      \n";
    cout << "Selection Sort generally performs the fewest swaps.\n";
    cout << "Selection Sort performs a fixed number of comparisons: n(n-1)/2.\n";
    cout << "Insertion Sort is often preferred for small or nearly sorted data.\n";

    // Free dynamically allocated memory
    delete[] original;
    delete[] bubble;
    delete[] selection;
    delete[] insertion;
    return 0;
}
