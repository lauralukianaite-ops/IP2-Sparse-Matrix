#include "SparseMatrix.h"
#include <iostream>

int main(){
    try{
        SM::SparseMatrix m1(5,5);
        std::cout << "\n\nCreated m1(5x5):\n" << m1.toString();

        //operator += (insert)
        m1 += {{0, 0}, 1.1};
        m1 += {{1, 1}, 2.2};
        m1 += {{2, 2}, 3.3};
        std::cout << "\nAfter inserting 3 elements:\n" << m1.toString();

        //operator[] (search by value)
        auto pos = m1[2.2];
        std::cout << "\nSearch for value 2.2 found at (" << pos.first << "," << pos.second << ")\n";

        //operator*= (update)
        m1 *= {{1, 1}, 10.0};
        std::cout << "\nAfter multiplying (1,1) by 10:\n" << m1.toString();

        //operator-= (delete)
        m1 -= {2, 2};
        std::cout << "\nAfter deleting (2, 2):\n" << m1.toString();

        //Copy constructor (deep copy)
        SM::SparseMatrix m2 = m1;
        std::cout << "\nm1 == m2? " << (m1 == m2 ? "YES" : "NO") << "\n";

        //Modify m2 to show independence
        m2 += {{3, 3}, 9.9};
        std::cout << "\nAfter adding (3,3)=9.9 to m2:\n";
        std::cout << "m1 == m2? " << (m1 == m2 ? "YES" : "NO") << "\n";
        std::cout << "m1 != m2? " << (m1 != m2 ? "YES" : "NO") << "\n";

        //Comparison operators
        std::cout << "m1 < m2 ?" << (m1 < m2 ? "YES" : "NO") << "\n";
        std::cout << "m1 <= m2? " << (m1 <= m2 ? "YES" : "NO") << "\n";
        std::cout << "m1 > m2? " << (m1 > m2 ? "YES" : "NO") << "\n";
        std::cout << "m1 >= m2? " << (m1 >= m2 ? "YES" : "NO") << "\n";

        //Assignment operator
        SM::SparseMatrix m3(5, 5);
        m3 = m1;
        std::cout << "\nm3 assigned from m1:\n" << m3.toString();

        //operator! (clear)
        !m3;
        std::cout << "\nm3 after clear:\n" << m3.toString();

        //MatrixException demo
        std::cout << "\nSearching for value 999.9 (not int matrix)...\n";
        try{
            (void)m1[999.9];
        } catch (const SM::MatrixException& e){
            std::cout << "Caught MatrixException: " << e.what() << "\n";
        }

        //invalid_argument demo
        std::cout << "\nTrying to create matrix with invalid dimensions...\n";
        try{
            SM::SparseMatrix bad(-1, 5);
        } catch (const std::invalid_argument& e){
            std::cout << "Caught invalid_argument: " << e.what() << "\n";
        }

    } catch(const SM::MatrixException& e){
        std::cerr << "Caught my error: " << e.what() << std::endl;
    } catch(const std::exception& e){
        std::cerr << "Caught standard error: " << e.what() << std::endl;
    }
    return 0;
}