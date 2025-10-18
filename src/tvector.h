#pragma once
#include <iostream>
#include <stdexcept>
#include <algorithm> // std::copy, std::swap

static constexpr size_t MAX_VECTOR_SIZE = 100000000;

template<typename T>
class TDynamicVector
{
protected:
  size_t size;
  T* pMem;

public:
  // -------------------- Constructors / Destructor --------------------
  TDynamicVector(size_t sz = 1);
  TDynamicVector(T* arr, size_t sz);
  TDynamicVector(const TDynamicVector<T>& v);
  TDynamicVector(TDynamicVector<T>&& v) noexcept;
  ~TDynamicVector();

  // -------------------- Assignment --------------------
  TDynamicVector<T>& operator=(const TDynamicVector<T>& v);
  TDynamicVector<T>& operator=(TDynamicVector<T>&& v) noexcept;

  // -------------------- Access --------------------
  size_t GetSize() const noexcept
  {
    return size;
  }

  T& operator[](size_t ind) noexcept
  {
    return pMem[ind];
  }

  const T& operator[](size_t ind) const noexcept
  {
    return pMem[ind];
  }

  T& at(size_t ind)
  {
    if (ind >= size)
    {
      throw std::out_of_range("Index out of range");
    }

    return pMem[ind];
  }

  const T& at(size_t ind) const
  {
    if (ind >= size)
    {
      throw std::out_of_range("Index out of range");
    }

    return pMem[ind];
  }

  // -------------------- Comparison --------------------
  bool operator==(const TDynamicVector<T>& v) const noexcept;
  bool operator!=(const TDynamicVector<T>& v) const noexcept;

  // -------------------- Scalar operations --------------------
  TDynamicVector<T> operator+(const T& val) const;
  TDynamicVector<T> operator-(const T& val) const;
  TDynamicVector<T> operator*(const T& val) const;

  // -------------------- Vector operations --------------------
  TDynamicVector<T> operator+(const TDynamicVector<T>& v) const;
  TDynamicVector<T> operator-(const TDynamicVector<T>& v) const;
  T operator*(const TDynamicVector<T>& v) const noexcept(noexcept(T()));

  // -------------------- Utility --------------------
  void swap(TDynamicVector<T>& lhs, TDynamicVector<T>& rhs) noexcept
  {
    std::swap(lhs.size, rhs.size);
    std::swap(lhs.pMem, rhs.pMem);
  }

  // -------------------- IO --------------------
  friend std::istream& operator>>(std::istream& istr, TDynamicVector<T>& v)
  {
    for (size_t i = 0; i < v.size; i++)
    {
      istr >> v.pMem[i];
    }

    return istr;
  }

  friend std::ostream& operator<<(std::ostream& ostr, const TDynamicVector<T>& v)
  {
    ostr << '(';

    if (v.size >= 1)
    {
      ostr << v.pMem[0];
    }

    for (size_t i = 1; i < v.size; i++)
    {
      ostr << ", " << v.pMem[i];
    }

    ostr << ')';

    return ostr;
  }
};

// -------------------- Constructors / Destructor --------------------

template <class T>
TDynamicVector<T>::TDynamicVector(size_t sz) : size(sz)
{
  if (sz == 0)
  {
    throw std::out_of_range("Vector size should be greater than zero");
  }

  if (sz > MAX_VECTOR_SIZE)
  {
    throw std::length_error("Vector size exceeds maximum allowed size");
  }

  pMem = new T[sz]();
}

template <class T>
TDynamicVector<T>::TDynamicVector(T* arr, size_t sz) : size(sz)
{
  if (arr == nullptr)
  {
    throw std::invalid_argument("Input array cannot be nullptr");
  }

  if (sz == 0)
  {
    throw std::out_of_range("Vector size should be greater than zero");
  }

  if (sz > MAX_VECTOR_SIZE)
  {
    throw std::length_error("Vector size exceeds maximum allowed size");
  }

  pMem = new T[sz];

  for (size_t i = 0; i < sz; i++)
  {
    pMem[i] = arr[i];
  }
}

template <class T>
TDynamicVector<T>::TDynamicVector(const TDynamicVector<T>& v) : size(v.size)
{
  pMem = new T[size];

  for (size_t i = 0; i < size; i++)
  {
    pMem[i] = v.pMem[i];
  }
}

template <class T>
TDynamicVector<T>::TDynamicVector(TDynamicVector<T>&& v) noexcept
{
  size = v.size;
  pMem = v.pMem;

  v.size = 0;
  v.pMem = nullptr;
}

template <class T>
TDynamicVector<T>::~TDynamicVector()
{
  if (pMem != nullptr)
  {
    delete[] pMem;
    pMem = nullptr;
  }
}

// -------------------- Assignment --------------------

template <class T>
TDynamicVector<T>& TDynamicVector<T>::operator=(const TDynamicVector<T>& v)
{
  if (this != &v)
  {
    if (size != v.size)
    {
      T* newMem = new T[v.size];
      delete[] pMem;

      pMem = newMem;
      size = v.size;
    }

    for (size_t i = 0; i < size; i++)
    {
      pMem[i] = v.pMem[i];
    }
  }

  return *this;
}

template <class T>
TDynamicVector<T>& TDynamicVector<T>::operator=(TDynamicVector<T>&& v) noexcept
{
  if (this != &v)
  {
    delete[] pMem;

    size = v.size;
    pMem = v.pMem;

    v.size = 0;
    v.pMem = nullptr;
  }

  return *this;
}

// -------------------- Comparison --------------------

template <class T>
bool TDynamicVector<T>::operator==(const TDynamicVector<T>& v) const noexcept
{
  if (size != v.size)
  {
    return false;
  }

  for (size_t i = 0; i < size; i++)
  {
    if (pMem[i] != v.pMem[i])
    {
      return false;
    }
  }

  return true;
}

template <class T>
bool TDynamicVector<T>::operator!=(const TDynamicVector<T>& v) const noexcept
{
  return !(*this == v);
}

// -------------------- Scalar operations --------------------

template <class T>
TDynamicVector<T> TDynamicVector<T>::operator+(const T& val) const
{
  TDynamicVector<T> result(size);

  for (size_t i = 0; i < size; i++)
  {
    result.pMem[i] = pMem[i] + val;
  }

  return result;
}

template <class T>
TDynamicVector<T> TDynamicVector<T>::operator-(const T& val) const
{
  TDynamicVector<T> result(size);

  for (size_t i = 0; i < size; i++)
  {
    result.pMem[i] = pMem[i] - val;
  }

  return result;
}

template <class T>
TDynamicVector<T> TDynamicVector<T>::operator*(const T& val) const
{
  TDynamicVector<T> result(size);

  for (size_t i = 0; i < size; i++)
  {
    result.pMem[i] = pMem[i] * val;
  }

  return result;
}

// -------------------- Vector operations --------------------

template <class T>
TDynamicVector<T> TDynamicVector<T>::operator+(const TDynamicVector<T>& v) const
{
  if (size != v.size)
  {
    throw std::invalid_argument("Vectors must be of the same size for addition");
  }

  TDynamicVector<T> result(size);

  for (size_t i = 0; i < size; i++)
  {
    result.pMem[i] = pMem[i] + v.pMem[i];
  }

  return result;
}

template <class T>
TDynamicVector<T> TDynamicVector<T>::operator-(const TDynamicVector<T>& v) const
{
  if (size != v.size)
  {
    throw std::invalid_argument("Vectors must be of the same size for subtraction");
  }

  TDynamicVector<T> result(size);

  for (size_t i = 0; i < size; i++)
  {
    result.pMem[i] = pMem[i] - v.pMem[i];
  }

  return result;
}

template <class T>
T TDynamicVector<T>::operator*(const TDynamicVector<T>& v) const noexcept(noexcept(T()))
{
  if (size != v.size)
  {
    throw std::invalid_argument("Vectors must be of the same size for dot product");
  }

  T result = T();

  for (size_t i = 0; i < size; i++)
  {
    result += pMem[i] * v.pMem[i];
  }

  return result;
}
