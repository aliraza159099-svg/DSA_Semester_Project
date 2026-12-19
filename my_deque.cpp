#include "raylib.h"
#include "my_deque.h"
#include <iostream>

template <typename T>
my_deque<T>::my_deque(int limit)
{
    front = 0;
    rear = 0;
    counter = 0;
    maxSize = limit;
    array = new T[limit];//dynamic array to access the sanke segments
}
//the destructor method
template <typename T>
my_deque<T>::~my_deque()
{
    delete[] array;
};

//method to insert the friont
template <typename T>
void my_deque<T>::insertFront(T data)
{
    //check whether we have enough space to add new segment
    if (counter >= maxSize)
    {
        std::cout << "The deque is full \n";
        return;
    }

    // Updating the front position so that it goes around
    // To the end;
    front = (front - 1 + maxSize) % maxSize;
    array[front] = data;
    counter++;
}
template <typename T>
void my_deque<T>::deleteFront()
{

    if (counter == 0)
    {
        std::cout << "The deque is empty \n";
        return;
    }

    // Updating the front so it moves forward;
    front = (front + 1) % maxSize;
    counter--;
};

template <typename T>
void my_deque<T>::insertRear(T data)
{
    if (counter >= maxSize)
    {
        std::cout << "The deque is full \n";
        return;
    }

    array[rear] = data;
    rear = (rear + 1) % maxSize;
    counter++;
};
template <typename T>
void my_deque<T>::deleteRear()
{
    if (counter == 0)
    {
        std::cout << "The deque is empty \n";
        return;
    }

    rear = (rear - 1 + maxSize) % maxSize;
    counter--;
};

// Overloading the [] operator
template <typename T>
T &my_deque<T>::operator[](const int i)
{
    if (i < 0 || i >= counter)
    {
        std::cout << "Index out of bounds " << std::endl;
    }
    return array[(front + i) % maxSize];
};

template <typename T>
T my_deque<T>::getFront()
{

    return this->array[front];
}
template <typename T>
T my_deque<T>::getRear()
{
    return this->array[(rear - 1 + maxSize) % maxSize];
}

template class my_deque<Vector2>;