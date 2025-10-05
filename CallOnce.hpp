#pragma once
#include <iostream>
#include <memory>
#include <mutex>

class CallOnceSingleton {
    private:
        static std::unique_ptr<CallOnceSingleton> instanceptr;
        static std::once_flag initFlag;

        CallOnceSingleton() {
            std::cout<<"Singleton call once is created.\n";
        }

    public:
        static CallOnceSingleton& getInstance() {
            std::call_once(initFlag, [](){
                instanceptr.reset(new CallOnceSingleton);
            });

            return *instanceptr;
        }

        void doWork() { std::cout << "Singleton (call_once) working\n"; }

        CallOnceSingleton (const CallOnceSingleton&) = delete;
        CallOnceSingleton& operator=(const CallOnceSingleton&) = delete;

        ~CallOnceSingleton() {
            std::cout<<"singleton call once is destroyed.\n";
        }

};

std::unique_ptr<CallOnceSingleton> CallOnceSingleton::instanceptr;
std::once_flag CallOnceSingleton::initFlag;