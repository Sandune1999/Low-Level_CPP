#pragma once
#include <iostream>

class MeyerSingleton {
    private:
        MeyerSingleton() {
            std::cout<<"Meyer singleton instance is getting created\n";
        }

        ~MeyerSingleton() {
            std::cout<<"Meyer singleton instance is getting destroyed\n";
        }

    public:
        static MeyerSingleton& getInstance() {
            static MeyerSingleton instance;
            return instance;
        }

        //to prevent assignment or copying
        MeyerSingleton(const MeyerSingleton&) = delete;
        MeyerSingleton& operator=(const MeyerSingleton&) = delete;

        //to prevent std::move()
        MeyerSingleton(MeyerSingleton&&) = delete; 
        MeyerSingleton& operator=(MeyerSingleton&&) = delete;

        static void dummyFun() {
            std::cout<<"Meyer Singleton is working\n";
        }
};