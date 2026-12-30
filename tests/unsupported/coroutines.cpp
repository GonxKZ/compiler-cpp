// The numbers of Fibonacci, one each time that somebody asks for the next.
//
// unsupported: 58 corrutinas

namespace std {
template <typename Result, typename...>
struct coroutine_traits {
    using promise_type = typename Result::promise_type;
};

template <typename Promise = void>
struct coroutine_handle {
    void* address;

    static coroutine_handle from_address(void* address) noexcept { return {address}; }
    static coroutine_handle from_promise(Promise& promise) {
        return {__builtin_coro_promise(&promise, alignof(Promise), true)};
    }
    Promise& promise() const {
        return *static_cast<Promise*>(__builtin_coro_promise(address, alignof(Promise), false));
    }
    void resume() const { __builtin_coro_resume(address); }
    void destroy() const { __builtin_coro_destroy(address); }
};

struct suspend_always {
    bool await_ready() noexcept { return false; }
    template <typename Handle>
    void await_suspend(Handle) noexcept {}
    void await_resume() noexcept {}
};
}  // namespace std

struct Generator {
    struct promise_type {
        int value;

        Generator get_return_object() {
            return {std::coroutine_handle<promise_type>::from_promise(*this)};
        }
        std::suspend_always initial_suspend() { return {}; }
        std::suspend_always final_suspend() noexcept { return {}; }
        std::suspend_always yield_value(int next) {
            value = next;
            return {};
        }
        void return_void() {}
        void unhandled_exception() {}
    };

    std::coroutine_handle<promise_type> handle;
};

Generator fibonacci() {
    int a = 0;
    int b = 1;
    while (true) {
        co_yield a;
        int next = a + b;
        a = b;
        b = next;
    }
}

int main() {
    Generator numbers = fibonacci();
    int last = 0;
    for (int i = 0; i < 10; ++i) {
        numbers.handle.resume();
        last = numbers.handle.promise().value;
    }
    numbers.handle.destroy();
    return last;
}
