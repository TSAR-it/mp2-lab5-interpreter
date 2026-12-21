#ifndef TSTACK_CPP
#define TSTACK_CPP

#include "tstack.h"
#include <algorithm>
#include <utility>

template<class T>
TStack<T>::TStack(int size) : capacity(size), count(0)
{
  if (capacity <= 0)
    throw "Invalid stack capacity";
  pMem = new T[capacity];
}

template<class T>
TStack<T>::TStack(const TStack& other) : TStack(other.capacity)
{
  other.CopyTo(pMem);
  count = other.count;
}

template<class T>
TStack<T>::~TStack()
{
  delete[] pMem;
}

template<class T>
void TStack<T>::CopyTo(T* destination) const
{
  std::copy(pMem, pMem + count, destination);
}

template<class T>
void TStack<T>::Swap(TStack& other) noexcept
{
  std::swap(capacity, other.capacity);
  std::swap(count, other.count);
  std::swap(pMem, other.pMem);
}

template<class T>
TStack<T>& TStack<T>::operator=(const TStack& other)
{
  if (this != &other)
  {
    // После обмена деструктор copy освободит прежний массив этого стека.
    TStack copy(other);
    Swap(copy);
  }
  return *this;
}

template<class T>
int TStack<T>::GetSize() const
{
  return count;
}

template<class T>
int TStack<T>::GetCapacity() const
{
  return capacity;
}

template<class T>
bool TStack<T>::IsEmpty() const
{
  return count == 0;
}

template<class T>
bool TStack<T>::IsFull() const
{
  return count == capacity;
}

template<class T>
void TStack<T>::Grow()
{
  const int maxInt = ~0u >> 1;
  if (capacity > maxInt / 2)
    throw "Cannot double stack capacity";

  // Меняем массив только после успешного копирования всех элементов.
  TStack larger(capacity * 2);
  CopyTo(larger.pMem);
  larger.count = count;
  Swap(larger);
}

template<class T>
void TStack<T>::Push(const T& value)
{
  if (IsFull())
    Grow();
  pMem[count] = value;
  ++count;
}

template<class T>
T TStack<T>::Pop()
{
  T value = Top();
  --count;
  return value;
}

template<class T>
T TStack<T>::Top() const
{
  if (IsEmpty())
    throw "Stack is empty";
  // Индексы начинаются с нуля, поэтому последний элемент имеет индекс count - 1.
  return pMem[count - 1];
}

#endif
