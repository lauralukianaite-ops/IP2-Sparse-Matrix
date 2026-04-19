#include "SparseMatrix.h"
#include <sstream>
#include <iomanip>

namespace SM{

    //MatrixException implementation
    MatrixException::MatrixException(const std::string& msg)  : std::runtime_error(msg) {}

    struct Node {
        int r, c;
        double val;
        Node* next;
        Node(int row, int col, double v, Node* n = nullptr) : r(row), c(col), val(v), next(n) {}
    };

    class SparseMatrix::Impl{
        public:
            int rows, cols;
            Node* head;
            int elementCount;

            Impl(int r, int c) : rows(r), cols(c), head(nullptr), elementCount(0) {}

            ~Impl() {
                clear();
            }

            void clear(){
                while (head) {
                    Node* temp = head;
                    head = head->next;
                    delete temp;
                }
                elementCount = 0;
            }

            Node* find(int r, int c) const {
                Node* curr = head;
                while (curr) {
                    if (curr->r == r && curr->c == c) {
                        return curr;
                    }
                    if (curr->r > r || (curr->r == r && curr->c > c)) {
                        break;
                    }
                    curr = curr->next;
                }
                return nullptr;
            }

            void set(int r, int c, double v) {
                Node** pp = &head;
                while (*pp) {
                    if ((*pp)->r == r && (*pp)->c == c){
                        (*pp)->val = v;
                        return;
                    }
                    if ((*pp)->r > r || ((*pp)->r == r && (*pp)->c > c))
                        break;
                    pp = &((*pp)->next);
                }
                *pp = new Node(r, c, v, *pp);
                elementCount++;
            }

            int lexCompare(const Impl& other) const {
                if (rows != other.rows) {
                    return (rows < other.rows) ? -1 : 1;
                }

                if (cols != other.cols) {
                    return (cols < other.cols) ? -1 : 1;
                }
                    
                Node* a = head;
                Node* b = other.head;

                while (a && b){
                    if(a->r != b->r) {
                        return (a->r < b->r) ? -1 : 1;
                    }
                    if(a->c != b->c) {
                        return (a->c < b->c) ? -1 : 1;
                    }  
                    if(a->val != b->val) {
                        return (a->val < b->val) ? -1 : 1;
                    }
                    a = a->next;
                    b = b->next;
                }

                if (!a && b) {
                    return -1;
                }
                if (a && !b) {
                    return 1;
                }
                return 0;
            }
            int sizeCompare(const Impl& other) const {
                if (elementCount != other.elementCount)
                    return (elementCount > other.elementCount) ? -1 : 1;
                return lexCompare(other);
            }
    };

    //Constructor
    SparseMatrix::SparseMatrix(int rows, int cols){
        if(rows <= 0 || cols <= 0){
            throw std::invalid_argument("Dimensions must be positive!");
        }
        pImpl = new Impl(rows, cols);
    }

    //Destructor
    SparseMatrix::~SparseMatrix(){
        delete pImpl;
    }

    std::string SparseMatrix::toString() const{
        std::ostringstream oss;
        oss << "===SparseMatrix Info===\n";
        oss << "Dimensions : " << pImpl->rows << " x " << pImpl->cols << "\n";
        oss << "Capacity   : " << (long long)pImpl->rows * pImpl->cols << " elements\n";
        oss << "Non-zero   : " << pImpl->elementCount << "\n";
        oss << "Sparsity   : ";
        
        long long totalElements = (long long)pImpl->rows * pImpl->cols;

        if (totalElements > 0) {
            double sparsity = 100.0 * (1.0 - (double)pImpl->elementCount / totalElements);
            oss << std::fixed << std::setprecision(1) << sparsity << "%\n";
        } else {
            oss << "N/A\n";
        }

        oss << "Elements   : ";
        if (!pImpl->head) {
            oss << "(empty)\n";
        } else {
            oss << "\n";
            Node* curr = pImpl->head;
            while (curr) {
                oss << "  [" << curr->r << "][" << curr->c << "] = " << curr->val << "\n";
                curr = curr->next;
            }
        }
        oss << "=======================\n";
        return oss.str();
    }

    //Copy constructor
    SparseMatrix::SparseMatrix(const SparseMatrix& other){
        pImpl = new Impl(other.pImpl->rows, other.pImpl->cols);
        Node* curr = other.pImpl->head;
        while (curr) {
            pImpl->set(curr->r, curr->c, curr->val);
            curr = curr->next;
        }
    }

    //Assign operator (=)
    SparseMatrix& SparseMatrix::operator=(const SparseMatrix& other){
        if(this != &other){
            pImpl->clear();
            pImpl->rows = other.pImpl->rows;
            pImpl->cols = other.pImpl->cols;
            Node* curr = other.pImpl->head;
            while (curr) {
                pImpl->set(curr->r, curr->c, curr->val);
                curr = curr->next;
            }
        }
        return *this;
    }

    //Insert (+=)
    void SparseMatrix::operator+=(const std::pair<std::pair<int, int>, double>& element){
        int r = element.first.first;
        int c = element.first.second;

        if( r < 0 || r >= pImpl->rows || c < 0 || c >= pImpl->cols){
            throw MatrixException("Index out of bounds!");
        }
        pImpl->set(r, c, element.second);
    }

    //Update (*=)
    void SparseMatrix::operator*=(const std::pair<std::pair<int, int>, double>& update){
        Node* n = pImpl->find(update.first.first, update.first.second);
        if(!n) {
            throw MatrixException("Cannot update non-existing element!");
        }
        n->val *= update.second;
    }

    //Delete (-=)
    void SparseMatrix::operator-=(const std::pair<int, int>& pos){
        int r = pos.first;
        int c = pos.second;

        if( r < 0 || r >= pImpl->rows || c < 0 || c >= pImpl->cols){
            throw MatrixException("Index out of bounds!");
        }

        Node** pp = &pImpl->head;
        while (*pp) {
            if ((*pp)->r == pos.first && (*pp)->c == pos.second) {
                Node* temp = *pp;
                *pp = (*pp)->next;
                delete temp;
                pImpl->elementCount--;
                return;
            }
            pp = &((*pp)->next);
        }
        throw MatrixException("Element not found at given position!");
    }

    //Search
    std::pair<int, int> SparseMatrix::operator[](double value) const {
        Node* curr = pImpl->head;
        while (curr) {
            if ( curr->val == value){
                return {curr->r, curr->c};
            }
            curr = curr->next;
        }
        throw MatrixException("Value not found in matrix!");
    }

    //Are matrices not equal?
    void SparseMatrix::operator!() {
        pImpl->clear();
    }

    bool SparseMatrix::operator==(const SparseMatrix& o) const { 
        return pImpl->lexCompare(*o.pImpl) == 0; 
    }

    bool SparseMatrix::operator!=(const SparseMatrix& o) const { 
        return pImpl->lexCompare(*o.pImpl) != 0; 
    }

    bool SparseMatrix::operator<(const SparseMatrix& o) const { 
        return pImpl->sizeCompare(*o.pImpl) < 0; 
    }

    bool SparseMatrix::operator<=(const SparseMatrix& o) const { 
        return pImpl->sizeCompare(*o.pImpl) <= 0; 
    }

    bool SparseMatrix::operator>(const SparseMatrix& o) const { 
        return pImpl->sizeCompare(*o.pImpl) > 0; 
    }

    bool SparseMatrix::operator>=(const SparseMatrix& o) const { 
        return pImpl->sizeCompare(*o.pImpl) >= 0; 
    }
}

