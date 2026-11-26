#include "BasicAbstractOvalFinder.h"
#include "orderly-abstract-oval-finders/OrderlyAbstractOvalFinder_V1.h"
#include "orderly-abstract-oval-finders/OrderlyAbstractOvalFinder_V2.h"
#include <string>
#include <stdexcept>

enum class Algorithm {
    Basic,
    Orderly,
    OrderlyHybrid_V1,
    OrderlyHybrid_V2
};

int main(int argc, char** argv) {
    int order;
    if (argc <= 1) {
        std::cout << "No order provided\n";
        std::exit(1);
    }
    try {
        order = std::stoi(argv[1]);
    } catch (std::invalid_argument& ex) {
        std::cout << "Invalid order '" << argv[1] << "' provided\n";
        std::exit(1);
    }
    Algorithm alg = Algorithm::OrderlyHybrid_V2;
    if (argc >= 3) {
        try {
            alg = static_cast<Algorithm>(std::stoi(argv[2]));
        } catch (std::invalid_argument& ex) {
            std::cout << "Invalid algorithm '" << argv[2] << "' specified\n";
            std::exit(1);
        }
    }
    switch (alg) {
        case Algorithm::Basic:
            printAllAbstractOvalsWithIsomorphsRemoved(order);
            break;
        case Algorithm::Orderly:
            OAOF_V1::printAllAbstractOvalsOfOrder(order, false);
            break;
        case Algorithm::OrderlyHybrid_V1:
            OAOF_V1::printAllAbstractOvalsOfOrder(order, true);
            break;
        case Algorithm::OrderlyHybrid_V2:
            OAOF_V2::printAllAbstractOvalsOfOrder(order);
            break;
        default:
            std::cout << "Invalid algorithm '" << argv[2] << "' specified\n";
            std::exit(1);
    }
    std::exit(0);
}