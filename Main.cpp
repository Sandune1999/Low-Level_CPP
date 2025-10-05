#include "Meyer.hpp"
#include "AtomicSingleton.hpp"
#include "CallOnce.hpp"


int main() {

    //Meyer singleton
    MeyerSingleton::getInstance().dummyFun();


    //using primitive method using atomic and memory
    AtomicSingleton* a1 = AtomicSingleton::getInstance();
    AtomicSingleton* a2 = AtomicSingleton::getInstance();
    std::cout << "Same instance? " << (a1 == a2 ? "Yes" : "No") << "\n";


    //using call_once methods
    // CallOnceSingleton* b1 = CallOnceSingleton::getInstance();
    // b1->getInstance();
    CallOnceSingleton::getInstance().doWork();
    return 0;
}