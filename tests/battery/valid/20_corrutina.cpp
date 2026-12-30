#include <coroutine>

struct Gen {
    struct promise_type {
        int valor = 0;
        Gen get_return_object() { return Gen{std::coroutine_handle<promise_type>::from_promise(*this)}; }
        std::suspend_always initial_suspend() noexcept { return {}; }
        std::suspend_always final_suspend() noexcept { return {}; }
        std::suspend_always yield_value(int v) { valor = v; return {}; }
        void return_void() {}
        void unhandled_exception() {}
    };
    std::coroutine_handle<promise_type> h;
    ~Gen() { if (h) h.destroy(); }
};

Gen contar() {
    for (int i = 0; i < 3; ++i) co_yield i;
}

int main() {
    Gen g = contar();
    g.h.resume();
    return g.h.promise().valor;
}
