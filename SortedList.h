#ifndef SORTEDLIST_H
#define SORTEDLIST_H

#include <string>
#include <stdexcept>

// Namespace for sorted data structure implementations
namespace SortedDS {

    //Exception thrown when attempting to insert a duplicate element
    class DuplicateException : public std::logic_error {
    public:
        DuplicateException() : std::logic_error("ERROR: number already exists!") {}
    };
}

// Sorted list of integers implemented as singly linked list
class SortedList {
private:
    struct Impl;
    Impl* pImpl;

public:
    // Creates an empty list
    SortedList();
    // Copy constructor
    SortedList(const SortedList& other);
    // Copy assignment operator
    SortedList& operator=(const SortedList& other);
    // Frees allocated memory
    ~SortedList();

    //Inserts a value
    SortedList& operator+=(int value); 
    // Removes a value
    SortedList& operator-=(int value);
    // Replaces an element
    SortedList& operator*=(std::pair<int,int> p);
    // Alternative replace operator
    SortedList& operator%=(std::pair<int,int> p);
    // Clears all elements
    SortedList& operator!();

    // Returns the postion of a value
    int operator[](int value) const;

    bool operator==(const SortedList& other) const;
    bool operator!=(const SortedList& other) const;
    bool operator< (const SortedList& other) const;
    bool operator<=(const SortedList& other) const;
    bool operator> (const SortedList& other) const;
    bool operator>=(const SortedList& other) const;

    // Returns the number of elements
    int  getSize()   const;
    // Returns true if the list is empty
    bool isEmpty()   const;
    // Returns a string list
    std::string toString() const;
};

#endif
