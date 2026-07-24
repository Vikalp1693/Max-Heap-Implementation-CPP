/*
---------------------------------------------------------
Project : Max Heap Implementation in C++
Author  : Vikalp Pandey
Description:
A menu-driven Max Heap implementation using arrays.

Features:
- Insert Score
- Display Leaderboard
- View Highest Score
- Remove Highest Score
- Heapify Up
- Heapify Down
---------------------------------------------------------
*/

#include <iostream>
#include <iomanip>

using namespace std;

class MaxHeap
{
private:
    int *heapArray;
    int capacity;
    int size;

    void heapifyUp(int index)
    {
        while (index > 0)
        {
            int parent = (index - 1) / 2;

            if (heapArray[parent] >= heapArray[index])
                break;

            swap(heapArray[parent], heapArray[index]);

            index = parent;
        }
    }

    void heapifyDown(int index)
    {
        while (true)
        {
            int largest = index;
            int left = (2 * index) + 1;
            int right = (2 * index) + 2;

            if (left < size && heapArray[left] > heapArray[largest])
                largest = left;

            if (right < size && heapArray[right] > heapArray[largest])
                largest = right;

            if (largest == index)
                break;

            swap(heapArray[index], heapArray[largest]);

            index = largest;
        }
    }

public:
    MaxHeap(int cap)
    {
        capacity = cap;
        size = 0;
        heapArray = new int[capacity];
    }

    ~MaxHeap()
    {
        delete[] heapArray;
    }

    bool isEmpty() const
    {
        return size == 0;
    }

    bool isFull() const
    {
        return size == capacity;
    }

    void insert(int score)
    {
        if (isFull())
        {
            cout << "\nHeap is Full!\n";
            return;
        }

        heapArray[size] = score;
        heapifyUp(size);
        size++;

        cout << "\nScore inserted successfully.\n";
    }

    void removeTop()
    {
        if (isEmpty())
        {
            cout << "\nLeaderboard is empty.\n";
            return;
        }

        cout << "\nRemoved Top Score : " << heapArray[0] << endl;

        heapArray[0] = heapArray[size - 1];
        size--;

        if (size > 0)
            heapifyDown(0);
    }

    void getTop() const
    {
        if (isEmpty())
        {
            cout << "\nLeaderboard is empty.\n";
            return;
        }

        cout << "\nHighest Score : " << heapArray[0] << endl;
    }

    void display() const
    {
        if (isEmpty())
        {
            cout << "\nLeaderboard is empty.\n";
            return;
        }

        cout << "\n=================================\n";
        cout << "         GAME LEADERBOARD\n";
        cout << "=================================\n";

        for (int i = 0; i < size; i++)
        {
            cout << "Rank " << i + 1 << " : " << heapArray[i] << endl;
        }

        cout << "=================================\n";
    }
};

int main()
{
    int capacity;

    cout << "=========================================\n";
    cout << "       MAX HEAP IMPLEMENTATION\n";
    cout << "=========================================\n";

    cout << "Enter Heap Capacity : ";
    cin >> capacity;

    MaxHeap leaderboard(capacity);

    int choice;
    int score;

    do
    {
        cout << "\n=========================================\n";
        cout << "               MAIN MENU\n";
        cout << "=========================================\n";
        cout << "1. Insert Score\n";
        cout << "2. Display Leaderboard\n";
        cout << "3. View Highest Score\n";
        cout << "4. Remove Highest Score\n";
        cout << "5. Exit\n";
        cout << "=========================================\n";
        cout << "Enter Choice : ";

        cin >> choice;

        switch (choice)
        {
        case 1:
            cout << "\nEnter Score : ";
            cin >> score;

            leaderboard.insert(score);
            break;

        case 2:
            leaderboard.display();
            break;

        case 3:
            leaderboard.getTop();
            break;

        case 4:
            leaderboard.removeTop();
            break;

        case 5:
            cout << "\nThank you for using Max Heap Program.\n";
            break;

        default:
            cout << "\nInvalid Choice!\n";
        }

    } while (choice != 5);

    return 0;
}