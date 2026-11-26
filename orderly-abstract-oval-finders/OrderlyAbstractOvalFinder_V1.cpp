#include "OrderlyAbstractOvalFinder_V1.h"
#include <optional>

namespace OAOF_V1 {

    void printAllAbstractOvalsOfOrder(int order, bool shouldUseHybrid) {
        if (order < 2 || order > 10) {
            std::cerr << "Order " << order << " is not supported\n";
        } else {
            switch (order) {
            case 2:
                printAllAbstractOvals<2>();
                break;
            case 3:
                printAllAbstractOvals<3>();
                break;
            case 4:
                printAllAbstractOvals<4>();
                break;
            case 5:
                printAllAbstractOvals<5>();
                break;
            case 6:
                printAllAbstractOvals<6>();
                break;
            case 7:
                printAllAbstractOvals<7>();
                break;
            case 8:
                printAllAbstractOvals<8>(shouldUseHybrid ? std::optional(6) : std::nullopt);
                break;
            case 9:
                printAllAbstractOvals<9>(shouldUseHybrid ? std::optional(8) : std::nullopt);
                break;
            case 10:
                printAllAbstractOvals<10>();
                break;
            }
        }
    }
}