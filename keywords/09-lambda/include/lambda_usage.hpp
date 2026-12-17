#pragma once

// [09] lambda — 과제 (src/lambda_usage.cpp 의 TODO 만 구현)
// 공통 조건
// - 이 헤더의 선언·데이터 멤버와 inline 구현은 바꾸지 않는다
// - 각 과제는 람다로 푼다. 이름 있는 함수 객체(struct)나 bind 를 만들지 않는다
// - 성능 요구 없음

struct Player
{
    string name;
    int level;
};

// ---- A. 동작 익히기 ----

// A1. threshold 보다 큰 값의 수. count_if 에 값 캡처 람다를 넘긴다
int count_greater(const vector<int>& values, int threshold);

// A2. 부를 때마다 start, start + 1, start + 2, ... 를 돌려주는 함수
// - 람다 안에 상태를 둔다 (mutable 또는 초기화 캡처). 결과마다 상태가 따로 있다
function<int()> make_counter(int start);

// A3. level 내림차순, level 이 같으면 name 오름차순으로 정렬한다. sort 에 비교 람다를 넘긴다
void sort_by_level(vector<Player>& players);

// A4. 길이가 min_length 보다 짧은 이름을 지운다 (나머지 순서 유지). erase + remove_if
void remove_short_names(vector<string>& names, size_t min_length);

// ---- B. 응용: 지연 작업과 캡처 수명 ----

// 시간 순서대로 작업을 실행하는 스케줄러 (게임 서버의 타이머 큐)
class TaskScheduler
{
public:
    // at 시각에 task 를 실행하도록 등록한다
    void schedule(int at, function<void()> task)
    {
        _tasks.push_back(Entry{at, _nextOrder++, move(task)});
    }

    // now 이하 시각의 작업을 시각 순서(같으면 등록 순서)로 실행하고 지운다. 실행한 수를 돌려준다
    int run_until(int now)
    {
        stable_sort(_tasks.begin(), _tasks.end(), [](const Entry& a, const Entry& b) { return a.at < b.at; });
        vector<function<void()>> due;
        auto it = _tasks.begin();
        while (it != _tasks.end() && it->at <= now)
        {
            due.push_back(move(it->task));
            ++it;
        }
        _tasks.erase(_tasks.begin(), it);
        for (function<void()>& task : due)
        {
            task();
        }
        return static_cast<int>(due.size());
    }

    size_t pending() const
    {
        return _tasks.size();
    }

private:
    struct Entry
    {
        int at;
        int order;
        function<void()> task;
    };

    vector<Entry> _tasks;
    int _nextOrder = 0;
};

// 채팅방. 반드시 make_shared<Room> 으로 만든다
// 스케줄러에 등록한 작업은 Room 을 살려 두지 않는다. 실행 때 Room 이 이미 없으면 아무것도 하지 않는다
class Room : public enable_shared_from_this<Room>
{
public:
    explicit Room(string roomName) : _name(move(roomName))
    {
    }

    // B1. at 시각에 message 를 _log 에 추가하는 작업을 등록한다
    // - message 는 람다 안으로 이동한다 (초기화 캡처)
    // - this 나 shared_ptr 을 캡처하지 않는다. weak_ptr 을 캡처하고 실행 때 lock 한다
    void schedule_message(TaskScheduler& scheduler, int at, string message);

    // B2. at 시각에 _closed 를 true 로 만드는 작업을 등록한다. 캡처 조건은 B1 과 같다
    void schedule_close(TaskScheduler& scheduler, int at);

    const vector<string>& log() const
    {
        return _log;
    }

    bool closed() const
    {
        return _closed;
    }

private:
    string _name;
    vector<string> _log;
    bool _closed = false;
};
