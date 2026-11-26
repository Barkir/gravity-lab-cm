#pragma once 

#include <vector>
#include <unique_ptr>
// that's a singleton class
// so there is only 1 instance of such class per program instance
class App {
private:
    App() {} // making the constructor private so nobody could create it
    std::vector<std::unique_ptr<Desktop>> desktops;
public: 
    App(const App& app) = delete;
    App(App&& app) = delete;

    static const App& getInstance() {
        static App instance;
        return instance;
    }

};