#ifndef SPARSEMATRIX_H
#define SPARSEMATRIX_H

#include <string>
#include <stdexcept>
#include <utility>

/**
 * @namespace SM
 * @brief Custom namespace for the SparseMatrix project.
 */
namespace SM {
    /**
     * @class MatrixException
     * @brief Custom exception for SparseMatrix-specific errors.
     */
    class MatrixException : public std::runtime_error{
        public:
            /**
             * @brief Constructs a MatrixException with a message.
             * @param msg Description of the error.
             */
            explicit MatrixException(const std::string& msg);
    };

    /**
     * @class SparseMatrix
     * @brief Implementation of a Sparse Matrix as an Abstract Data Type (ADT).
     * This class stores only non-zero elements using a custom singly-linked list to optimize memory.
     * Features:
     * - Pimpl Idiom: Separates interface from implementation.
     * - RAII: Manages dynamic memory for the linked list.
     * - CRUD/DAVE: Supports Create, Read, Update, and Delete operations via operators.
     * - Deep Copy: Fully implements copy constructor and assignment operator.
     */

    class SparseMatrix{

        private:
            /**
            * @brief Forward declaration of the implementation class.
            */
            class Impl;

            /**
            * @brief Pointer to the private implementation (Pimpl Idiom).
            * This is the only private field, as per requirements.
            */
            Impl* pImpl;

        public: 
            /**
             * @brief Constructs a SparseMatrix with specified dimensions.
             * @param rows Number of rows (must be positive).
             * @param cols Number of columns (must be positive).
             * @throws std::invalid_argument if rows or cols <= 0.
             */
            SparseMatrix(int rows, int cols);

            /**
             * @brief Deep copy constructor.
             * @param other The matrix to copy from.
             */
            SparseMatrix(const SparseMatrix& other);

            /**
             * @brief Deep copy assignment operator.
             * @param other The matrix to assign from.
             * @return Reference to this matrix.
             */
            SparseMatrix& operator=(const SparseMatrix& other);

            /**
             * @brief Destructor. Frees dynamically allocated Impl object.
             */
            ~SparseMatrix();

            /**
             * @brief Deletes an element at specified position (DELETE).
             * @param pos Pair of {row, col} to remove.
             * @throws MatrixException if position is out of bounds.
             */
            void operator-=(const std::pair<int, int>& pos);

            /**
             * @brief Inserts or updates an element at the specified position (CREATE/UPDATE).
             * @param element Pair of {{row, col}, value}.
             * @throws MatrixException if position is out of bounds.
             */
            void operator+=(const std::pair<std::pair<int, int>, double>& element);

            /**
             * @brief Multiplies existing element's value by a given factor (UPDATE).
             * @param update Pair of {{row, col}, multiplier}.
             * @throws MatrixException if position is out of bounds or element does not exist.
             */
            void operator*=(const std::pair<std::pair<int, int>, double>& update);

            /**
             * @brief Searches for a value in the matrix and returns its position (READ).
             * @param value The value to search for.
             * @return A pair {row, col} of the first matching element.
             * @throws MatrixException if value is not found.
             */
            std::pair<int, int> operator[](double value) const;

            /**
             * @brief Returns a string representation of the matrix with aggregated info.
             * Includes dimensions, sparsity, and a list of non-zero elements.
             * @return string formatted summary.
             */
            std::string toString() const;

            /**
             * @brief Clears all elements from the matrix, making it empty.
             */
            void operator!();

            /** @name Comparison Operators
            * Logically aligned using lexicographical order (Total Ordering).
            */
            ///@{
            bool operator==(const SparseMatrix& other) const;
            bool operator!=(const SparseMatrix& other) const;
            bool operator<(const SparseMatrix& other) const;
            bool operator<=(const SparseMatrix& other) const;
            bool operator>(const SparseMatrix& other) const;
            bool operator>=(const SparseMatrix& other) const;
            ///@}
    };
}

#endif