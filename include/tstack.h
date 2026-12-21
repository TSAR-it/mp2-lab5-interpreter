#ifndef TSTACK_H
#define TSTACK_H

// Стек на массиве. Последним добавили — первым извлекли.
template<class T = int>
class TStack
{
private:
  int capacity;
  int count;
  T* pMem;

  void Grow();
  void Swap(TStack& other) noexcept;
  void CopyTo(T* destination) const;

public:
  explicit TStack(int size = 10);
  TStack(const TStack& other);
  ~TStack();
  TStack& operator=(const TStack& other);

  int GetSize() const;
  int GetCapacity() const;
  bool IsEmpty() const;
  bool IsFull() const;

  void Push(const T& value);
  T Pop();
  T Top() const;
};

// Компилятору нужны определения методов для каждого типа T.
#include "../src/tstack.cpp"

#endif
