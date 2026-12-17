#pragma once

// [26] thread — 과제 (src/thread_usage.cpp 의 TODO 만 구현)
// 공통 조건
// - 이 헤더의 선언·데이터 멤버와 inline 구현은 바꾸지 않는다
// - 만든 스레드는 함수가 끝나기 전에(또는 소멸자에서) 모두 join 한다. detach 금지
// - 공유 데이터는 mutex 로 보호한다 (atomic 은 41번 키워드). 바쁜 대기(while 로 계속 확인) 금지
// - 성능 요구 없음

// ---- A. 동작 익히기 ----

// A1. values 를 thread_count 개 구간으로 나눠 스레드마다 한 구간을 더하고, 부분합을 합친다
// - 스레드마다 자기 칸(partials[i])에만 쓴다. 이 경우 mutex 가 필요 없다
// - 전제: thread_count >= 1. 원소보다 스레드가 많아도 된다 (빈 구간)
long long parallel_sum(const vector<int>& values, int thread_count);

// A2. thread_count 개 스레드가 각자 per_thread 개의 번호를 하나의 vector 에 push_back 한다
// - 스레드 i 는 i * per_thread ~ i * per_thread + per_thread - 1 을 넣는다
// - lock_guard 로 보호한다. 결과는 오름차순으로 정렬해 돌려준다
vector<int> gather_ids(int thread_count, int per_thread);

// A3. async(launch::async) 로 다른 스레드에서 data 의 바이트 합을 계산하는 future
// - data 는 값으로 받아 작업 안으로 옮긴다 (호출한 쪽의 vector 가 먼저 사라져도 된다)
future<long long> checksum_async(vector<uint8_t> data);

// A4. async 로 레벨을 "읽는다": name 이 비었으면 작업 안에서 invalid_argument 를 던진다, 아니면 name 의 길이
// - 예외는 future::get 에서 다시 던져진다
future<size_t> load_level_async(string name);

// ---- B. 응용: 작업 큐와 워커 풀 ----

using Task = function<void()>;

// 여러 스레드가 함께 쓰는 작업 큐
class TaskQueue
{
public:
    // B1. 작업을 넣고 기다리는 스레드 하나를 깨운다. close 뒤에는 넣지 않고 false
    bool push(Task task);

    // B2. 작업이 올 때까지 기다렸다가 꺼내 out 에 담고 true
    // - close 됐고 남은 작업이 없으면 false (남은 작업은 close 뒤에도 꺼낼 수 있다)
    // - condition_variable::wait 에 조건(predicate)을 넘긴다 (가짜 깨어남 대비)
    bool pop(Task& out);

    // B3. 닫고 기다리는 모든 스레드를 깨운다
    void close();

private:
    mutex _mutex;
    condition_variable _ready;
    deque<Task> _tasks;
    bool _closed = false;
};

// 스레드 worker_count 개가 TaskQueue 에서 작업을 꺼내 실행한다
class WorkerPool
{
public:
    // B4. worker_count 개의 스레드를 시작한다. 각 스레드는 pop 이 false 가 될 때까지 작업을 실행한다
    explicit WorkerPool(int worker_count);

    // B4. 큐를 닫고 모든 스레드를 join 한다. 이미 넣은 작업은 모두 실행된 뒤에 끝난다
    ~WorkerPool();

    // B4. 작업을 넣는다
    void submit(Task task);

    WorkerPool(const WorkerPool&) = delete;
    WorkerPool& operator=(const WorkerPool&) = delete;

    size_t worker_count() const
    {
        return _workers.size();
    }

private:
    TaskQueue _queue;
    vector<thread> _workers;
};
