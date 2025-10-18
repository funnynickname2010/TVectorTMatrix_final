#pragma once
#include <iostream>
#include "TVector.h"

static constexpr size_t MAX_MATRIX_SIZE = 10000;

template<typename T>
class TDynamicMatrix : private TDynamicVector<TDynamicVector<T>>
{
  using TDynamicVector<TDynamicVector<T>>::pMem;
  using TDynamicVector<TDynamicVector<T>>::size;

public:
  // -------------------- Constructors --------------------
  TDynamicMatrix(size_t s = 1);

  // -------------------- Access --------------------
  using TDynamicVector<TDynamicVector<T>>::operator[];
  size_t GetSize() const noexcept
  {
    return size;
  }

  // -------------------- Comparison --------------------
  bool operator==(const TDynamicMatrix& m) const noexcept;
  bool operator!=(const TDynamicMatrix& m) const noexcept;

  // -------------------- Matrix-Scalar Operations --------------------
  TDynamicMatrix operator*(const T& val);

  // -------------------- Matrix-Vector Operations --------------------
  TDynamicVector<T> operator*(const TDynamicVector<T>& v);

  // -------------------- Matrix-Matrix Operations --------------------
  TDynamicMatrix operator+(const TDynamicMatrix& m);
  TDynamicMatrix operator-(const TDynamicMatrix& m);
  TDynamicMatrix operator*(const TDynamicMatrix& m);

  // -------------------- Utility --------------------
  void swap(TDynamicMatrix& lhs, TDynamicMatrix& rhs) noexcept;

  // -------------------- IO --------------------
  friend std::istream& operator>>(std::istream& istr, TDynamicMatrix<T>& v)
  {
    for (size_t i = 0; i < v.size; i++)
    {
      istr >> v.pMem[i];
      std::cout << std::endl;
    }

    return istr;
  }

  friend std::ostream& operator<<(std::ostream& ostr, const TDynamicMatrix<T>& v)
  {
    for (size_t i = 0; i < v.size; i++)
    {
      ostr << v.pMem[i] << std::endl;
    }

    return ostr;
  }
};

// -------------------- Constructors --------------------

template <class T>
TDynamicMatrix<T>::TDynamicMatrix(size_t s) : TDynamicVector<TDynamicVector<T>>(s)
{
  if (s == 0)
  {
    throw std::out_of_range("Matrix size should be greater than zero");
  }

  if (s > MAX_MATRIX_SIZE)
  {
    throw std::length_error("Matrix size exceeds maximum allowed size");
  }

  for (size_t i = 0; i < size; i++)
  {
    pMem[i] = TDynamicVector<T>(size);
  }
}

// -------------------- Comparison --------------------

template <class T>
bool TDynamicMatrix<T>::operator==(const TDynamicMatrix<T>& m) const noexcept
{
  if (size != m.size)
  {
    return false;
  }

  for (size_t i = 0; i < size; i++)
  {
    if (pMem[i] != m.pMem[i])
    {
      return false;
    }
  }

  return true;
}

template <class T>
bool TDynamicMatrix<T>::operator!=(const TDynamicMatrix<T>& m) const noexcept
{
  return !(*this == m);
}

// -------------------- Matrix-Scalar --------------------

template <class T>
TDynamicMatrix<T> TDynamicMatrix<T>::operator*(const T& val)
{
  TDynamicMatrix<T> result(size);

  for (size_t i = 0; i < size; i++)
  {
    result.pMem[i] = pMem[i] * val;
  }

  return result;
}

// -------------------- Matrix-Vector --------------------

template <class T>
TDynamicVector<T> TDynamicMatrix<T>::operator*(const TDynamicVector<T>& v)
{
  if (size != v.GetSize())
  {
    throw std::invalid_argument("Matrix columns must match vector size for multiplication");
  }

  TDynamicVector<T> result(size);

  for (size_t i = 0; i < size; i++)
  {
    result[i] = pMem[i] * v;
  }

  return result;
}

// -------------------- Matrix-Matrix --------------------

template <class T>
TDynamicMatrix<T> TDynamicMatrix<T>::operator+(const TDynamicMatrix<T>& m)
{
  if (size != m.size)
  {
    throw std::invalid_argument("Matrices must be of the same size for addition");
  }

  for (size_t i = 0; i < size; i++)
  {
    if (pMem[i].GetSize() != m.pMem[i].GetSize())
    {
      throw std::invalid_argument("Matrices must have rows of the same length for addition");
    }
  }

  TDynamicMatrix<T> result(size);

  for (size_t i = 0; i < size; i++)
  {
    result.pMem[i] = pMem[i] + m.pMem[i];
  }

  return result;
}

template <class T>
TDynamicMatrix<T> TDynamicMatrix<T>::operator-(const TDynamicMatrix<T>& m)
{
  if (size != m.size)
  {
    throw std::invalid_argument("Matrices must be of the same size for subtraction");
  }

  for (size_t i = 0; i < size; i++)
  {
    if (pMem[i].GetSize() != m.pMem[i].GetSize())
    {
      throw std::invalid_argument("Matrices must have rows of the same length for subtraction");
    }
  }

  TDynamicMatrix<T> result(size);

  for (size_t i = 0; i < size; i++)
  {
    result.pMem[i] = pMem[i] - m.pMem[i];
  }

  return result;
}

template <class T>
TDynamicMatrix<T> TDynamicMatrix<T>::operator*(const TDynamicMatrix<T>& m)
{
  if (size != m.size)
  {
    throw std::invalid_argument("Matrices must be of the same size for multiplication");
  }

  for (size_t i = 0; i < size; i++)
  {
    if (pMem[i].GetSize() != m.pMem[i].GetSize())
    {
      throw std::invalid_argument("Matrix rows must match for multiplication");
    }
  }

  TDynamicMatrix<T> result(size);

  for (size_t i = 0; i < size; i++)
  {
    for (size_t j = 0; j < size; j++)
    {
      result.pMem[i][j] = T();

      for (size_t k = 0; k < size; k++)
      {
        result.pMem[i][j] += pMem[i][k] * m.pMem[k][j];
      }
    }
  }

  return result;
}

// -------------------- Utility --------------------

template <class T>
void TDynamicMatrix<T>::swap(TDynamicMatrix& lhs, TDynamicMatrix& rhs) noexcept
{
  std::swap(lhs.size, rhs.size);
  std::swap(lhs.pMem, rhs.pMem);
}
