#include "SparseMatrix.h"
#include <iostream>
#include <cassert>
#include <string>
#include <fstream>

using namespace SM;
using namespace std;

struct Logger {
    ofstream logFile;
    Logger() : logFile("log.txt") {}
    template<typename T>
    Logger& operator<<(const T& val) {
        cout  << val;
        logFile << val;
        return *this;
    }
};

int main(){
    Logger log;

    log << "============================================================\n";
    log << "                  SparseMatrix Test\n";
    log << "============================================================\n\n";

    log << "[Test 1] (constructor): ";
    {
        SparseMatrix m(3, 3);
        string s = m.toString();
        assert(!s.empty());
        assert(s.find("3") != string::npos);
        log << "[PASS]\n\n";
        log << "Current state: \n" << s << "\n";
    }

    log << "------------------------------------------------------------\n\n";

    log << "[Test 2] (negative dimensions throw exception): ";
    {
        bool caught = false;
        try {
            SparseMatrix bad(-1, 3);
        } catch (const invalid_argument& e) {
            caught = true;
            log << "[PASS]\n\n";
            log << "  Exception: " << e.what() << "\n\n";
        }
        assert(caught);
    }

    log << "------------------------------------------------------------\n\n";

    log << "[Test 3] (operator+= insert): ";
    {
        SparseMatrix m(3, 3);
        m += {{0, 0}, 1.5};
        m += {{1, 1}, 2.5};
        m += {{2, 2}, 3.5};
        assert(m[1.5].first == 0 && m[1.5].second == 0);
        assert(m[2.5].first == 1 && m[2.5].second == 1);
        assert(m[3.5].first == 2 && m[3.5].second == 2);
        log << "[PASS]\n\n";
        log << "Current state: \n" << m.toString() << "\n";
    }

    log << "------------------------------------------------------------\n\n";

    log << "[Test 4] (operator+= out of bounds throws): ";
    {
        SparseMatrix m(3, 3);
        bool caught = false;
        try {
            m += {{5, 5}, 9.9};
        } catch (const MatrixException& e) {
            caught = true;
            log << "[PASS]\n\n";
            log << "  Exception: " << e.what() << "\n\n";
        }
        assert(caught);
    }

    log << "------------------------------------------------------------\n\n";

    log << "[Test 5] (operator[] search by value): ";
    {
        SparseMatrix m(3, 3);
        m += {{0, 1}, 7.7};
        
        pair<int, int> pos = m[7.7]; 
        assert(pos.first == 0 && pos.second == 1);
        
        log << "[PASS]\n\n";
        log << "Current state: \n" << m.toString() << "\n";
    }

    log << "------------------------------------------------------------\n\n";

    log << "[Test 6] (operator[] value not found throws): ";
    {
        SparseMatrix m(3, 3);
        bool caught = false;
        try {
            (void)m[999.9];
        } catch (const MatrixException& e) {
            caught = true;
            log << "[PASS]\n\n";
            log << "  Exception: " << e.what() << "\n\n";
        }
        assert(caught);
    }

    log << "------------------------------------------------------------\n\n";

    log << "[Test 7] (operator-= delete existing element): ";
    {
        SparseMatrix m(3, 3);
        m += {{1, 1}, 6.0};
        m -= {1, 1};
        
        bool notFound = false;
        try {
            m[6.0];
        } catch (const MatrixException&) {
            notFound = true;
        }
        assert(notFound);
        log << "[PASS]\n\n";
        log << "Current state: \n" << m.toString() << "\n";
    }

    log << "------------------------------------------------------------\n\n";

    log << "[Test 8] (operator-= out of bounds throws): ";
    {
        SparseMatrix m(3, 3);
        bool caught = false;
        try {
            m -= {9, 9};
        } catch (const MatrixException& e) {
            caught = true;
            log << "[PASS]\n\n";
            log << "  Exception: " << e.what() << "\n\n";
        }
        assert(caught);
    }

    log << "------------------------------------------------------------\n\n";

    log << "[Test 9] (operator-= non-existing element throws): ";
    {
        SparseMatrix m(3, 3);
        bool caught = false;
        try {
            m -= {1, 1};
        } catch (const MatrixException& e) {
            caught = true;
            log << "[PASS]\n\n";
            log << "Exception: " << e.what() << "\n\n";
        }
        assert(caught);
    }

    log << "------------------------------------------------------------\n\n";

    log << "[Test 10] (operator! clear): ";
    {
        SparseMatrix m(3, 3);
        m += {{0, 0}, 1.0};
        !m;
        
        bool empty = false;
        try {
            m[1.0];
        } catch (const MatrixException&) {
            empty = true;
        }
        assert(empty);
        log << "[PASS]\n\n";
        log << "Current state: \n" << m.toString() << "\n";
    }

    log << "------------------------------------------------------------\n\n";

    log << "[Test 11] (copy constructor): ";
    {
        SparseMatrix og(3, 3);
        og += {{0, 0}, 10.0};
        SparseMatrix copy(og);
        
        assert(copy == og);
        assert(copy[10.0].first == 0);

        copy += {{2,2}, 99.0};
        assert(og != copy);
        
        log << "[PASS]\n\n";
        log << "Current state (original): " << og.toString() << "\n";
        log << "Current state (copy modified): " << copy.toString() << "\n";
    }

    log << "------------------------------------------------------------\n\n";

    log << "[Test 12] (copy assignment): ";
    {
        SparseMatrix og(3, 3);
        og += {{0, 0}, 5.0};
        SparseMatrix assigned(3, 3);
        assigned = og;
        assert(assigned == og);
        assert(assigned[5.0].first == 0);
        
        log << "[PASS]\n\n";
        log << "Current state (assigned): " << assigned.toString() << "\n";
    }

    log << "------------------------------------------------------------\n\n";

    log << "[Test 13] (self-assignment): ";
    {
        SparseMatrix m(3, 3);
        m += {{0, 0}, 1.0};
        SparseMatrix& ref = m;
        m = ref;

        assert(m[1.0].first == 0);
        log << "[PASS]\n\n";
    }

    log << "------------------------------------------------------------\n\n";

    log << "[Test 14] (operator== and operator!=): ";
    {
        SparseMatrix a(3, 3), b(3, 3);
        a += {{0, 0}, 1.0};
        b += {{0, 0}, 1.0};
        assert(a == b);
        b += {{2, 2}, 3.0};
        assert(a != b);
        log << "[PASS]\n\n";
    }

    log << "------------------------------------------------------------\n\n";

    log << "[Test 15] (operator < / > (size-based ordering)): ";
    {
        SparseMatrix a(4, 4), b(4, 4);
        a += {{0, 0}, 1.0};
        b += {{0, 0}, 1.0};
        b += {{1, 1}, 2.0};
        assert(a < b);
        assert(b > a);
        assert(a <= b);
        assert(b >= a);
        assert(!(a > b));
        assert(!(b < a));
        log << "[PASS]\n\n";
    }

    log << "------------------------------------------------------------\n\n";

    log << "[Test 16] (operator <= and >= with equal matrices):): ";
    {
        SparseMatrix a(3, 3), b(3, 3);
        a += {{1, 1}, 5.0};
        b += {{1, 1}, 5.0};

        assert(a <= b);
        assert(a >= b);
        assert(!(a < b));
        assert(!(a > b));
        log << "[PASS]\n\n";
    }

    log << "------------------------------------------------------------\n\n";

    log << "[Test 17] (toString (agregate info)): ";
    {
        SparseMatrix m(2, 2);
        m += {{0, 1}, 3.0};
        string s = m.toString();
        assert(!s.empty());
        assert(s.find("2") != string::npos);
        assert(s.find("3") != string::npos);
        log << "[PASS]\n\n";
        log << "Current state: \n" << s << "\n";
    }

    log << "------------------------------------------------------------\n\n";

    log << "[Test 18] (operator*= update): ";
    {
        SparseMatrix m(3, 3);
        m += {{1, 1}, 4.0};
        m *= {{1, 1}, 2.5};
        auto pos = m[10.0];
        assert(pos.first == 1 && pos.second == 1);
        log << "[PASS]\n\n";
        log << "Current state:\n" << m.toString() << "\n";
    }

    log << "------------------------------------------------------------\n\n";

    log << "[Test 19] (operator*= non existing element throws): ";
    {
        SparseMatrix m(3, 3);
        bool caught = false;
        try {
            m *= {{0, 0}, 2.0};
        } catch (const MatrixException& e) {
            caught = true;
            log << "[PASS]\n\n";
            log << "  Exception: " << e.what() << "\n\n";
        }
        assert(caught);
    }

    log << "------------------------------------------------------------\n\n";

    log << "[Test 20] (total order: !(a<b) && !(b<a) => a==b): ";
    {
        SparseMatrix a(3, 3), b(3, 3);
        a += {{0, 0}, 7.0};
        b += {{0, 0}, 7.0};
        assert(!(a < b) && !(b < a));
        assert(a == b);
        log << "[PASS]\n\n";
    }

    log << "============================================================\n";
    log << "                  All tests passed!\n";
    log << "============================================================\n\n";
    return 0;
}