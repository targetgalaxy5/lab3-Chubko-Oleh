\
#include <iostream>
#include <thread>
#include <vector>
#include <latch>
#include <syncstream>
#include <chrono>

using namespace std;

// Dummy action executor: prints action done.
// In real assignment f(x,i) should perform the i-th action of set x.
void f(char name, int id) {
    // simulate short work (optional)
    std::this_thread::sleep_for(std::chrono::milliseconds(20));
    osyncstream(std::cout) << "З набору " << name << " виконано дію " << id << ".\n";
}

int main() {
    osyncstream(std::cout) << "Обчислення розпочато.\n";

    // Variant parameters (Variant 16, scheme #3)
    const int nt = 5;
    // counts per label
    const int A = 7, B = 6, C = 5, D = 6, E = 4, F = 7, G = 5, H = 5, I = 8, J = 5;

    // Latches used to signal completion of a full set of actions.
    // When a set X is finished, its latch reaches zero and dependent threads can continue.
    std::latch L_a(A), L_b(B), L_c(C), L_d(D), L_e(E), L_f(F), L_g(G), L_h(H), L_i(I), L_j(J);

    // We will create exactly nt worker threads (using jthread).
    std::vector<std::jthread> pool;
    pool.reserve(nt);

    // Thread 1: performs all actions of set 'a', then 'b', then 'e', then waits and performs 'i' when ready.
    pool.emplace_back([&](std::stop_token st){
        for(int i=1;i<=A;i++){ f('a', i); L_a.count_down(); }
        // after a is done, b can start in other threads that wait on L_a
        for(int i=1;i<=B;i++){ f('b', i); L_b.count_down(); }
        for(int i=1;i<=E;i++){ f('e', i); L_e.count_down(); }
        // wait for e,f,g,h to finish before i (but here thread 1 waits only on its latch L_i)
        L_i.wait();
        // print nothing more: i actions are produced by other threads in this hardcoded plan
    });

    // Thread 2: waits for 'a' to finish, does 'c', then waits for 'b' and does 'f', then later may assist j.
    pool.emplace_back([&](std::stop_token st){
        L_a.wait();
        for(int i=1;i<=C;i++){ f('c', i); L_c.count_down(); }
        L_b.wait();
        for(int i=1;i<=F;i++){ f('f', i); L_f.count_down(); }
        L_e.wait();
        L_f.wait();
        L_g.wait();
        L_h.wait();
        // after dependencies are ready, nothing left here in this simple hardcoded plan
    });

    // Thread 3: waits for 'a' then does 'd' then 'h'
    pool.emplace_back([&](std::stop_token st){
        L_a.wait();
        for(int i=1;i<=D;i++){ f('d', i); L_d.count_down(); }
        L_d.wait();
        for(int i=1;i<=H;i++){ f('h', i); L_h.count_down(); }
    });

    // Thread 4: waits for 'c' then does 'g'
    pool.emplace_back([&](std::stop_token st){
        L_c.wait();
        for(int i=1;i<=G;i++){ f('g', i); L_g.count_down(); }
    });

    // Thread 5: aggregator — waits for e,f,g,h and then performs sets i and j
    pool.emplace_back([&](std::stop_token st){
        L_e.wait();
        L_f.wait();
        L_g.wait();
        L_h.wait();
        // After all predecessors finished, perform i and j sets
        for(int i=1;i<=I;i++){ f('i', i); L_i.count_down(); }
        for(int i=1;i<=J;i++){ f('j', i); L_j.count_down(); }
    });

    // Wait for i and j to be finished (main thread can wait on their latches)
    L_i.wait();
    L_j.wait();

    osyncstream(std::cout) << "Обчислення завершено.\n";
    return 0;
}
