#include <cstdlib>
#include <ctime>
#include <iostream>

#include "RedBlackTree.h"

using namespace std;

int main() {

    srand(static_cast<unsigned int>(time(nullptr)));

    // Create simulated ID system.
    const int N = 3700000;

    clock_t start = clock();

    RedBlackTree rbt = RedBlackTree();

    for (int i = 0; i < N; i++) {

        rbt.Insert(i);
    }

    clock_t stop = clock();

    double duration =
        static_cast<double>(stop - start) /
        CLOCKS_PER_SEC;

    cout << "Collected "
         << rbt.Size()
         << " ID numbers in "
         << duration
         << " seconds."
         << endl;

    cout << endl;


    // Simulate 5 users leaving.

    cout << "REMOVE TIMES" << endl;

    int removed = 0;

    while (removed < 5) {

        int id = rand() % N;

        if (rbt.Contains(id)) {

            clock_t removeStart = clock();

            rbt.Remove(id);

            clock_t removeStop = clock();

            double removeDuration =
                static_cast<double>(
                    removeStop - removeStart
                ) / CLOCKS_PER_SEC;

            cout << "Remove("
                 << id
                 << ") took "
                 << removeDuration
                 << " seconds."
                 << endl;

            removed++;
        }
    }

    cout << endl;

    // Simulate 5 users joining.

    cout << "INSERT TIMES" << endl;

    int added = 0;

    while (added < 5) {

        // Generate a possible new ID.
        int id = rand() % (N * 2);

        if (!rbt.Contains(id)) {

            clock_t insertStart = clock();

            rbt.Insert(id);

            clock_t insertStop = clock();

            double insertDuration =
                static_cast<double>(
                    insertStop - insertStart
                ) / CLOCKS_PER_SEC;

            cout << "Insert("
                 << id
                 << ") took "
                 << insertDuration
                 << " seconds."
                 << endl;

            added++;
        }
    }

    cout << endl;

    cout << "Final number of IDs: "
         << rbt.Size()
         << endl;

    return 0;
}