#include "CorePch.h"
#include "TimerManager.h"
#include "TimerTask.h"
#include "TaskDispatcher.h"

void TimerManager::Start()
{
    _stopped = false;
    _timerThread = std::thread([this]() { TimerThreadFunc(); });
}

void TimerManager::Stop()
{
    _stopped = true;
    _cv.notify_one();

    if (_timerThread.joinable())
    {
        _timerThread.join();
    }
}

void TimerManager::TimerThreadFunc()
{
    while (not _stopped)
    {
        std::vector<TimerEntry> expired;

        {
            std::unique_lock lock(_mutex);

            while (true)
            {
                if (_stopped)
                {
                    return;
                }

                while (not _heap.empty() && _cancelledIds.contains(_heap.top()._id))
                {
                    _cancelledIds.erase(_heap.top()._id);
                    _heap.pop();
                }

                if (_heap.empty())
                {
                    _cv.wait(lock, [this]() { return _stopped.load() || not _heap.empty(); });
                    continue;
                }

                auto const nextExpire = _heap.top()._expireTime;
                if (nextExpire > Clock::now())
                {
                    _cv.wait_until(lock, nextExpire);
                    continue;
                }

                break;
            }

            auto const now = Clock::now();
            while (not _heap.empty())
            {
                if (_cancelledIds.contains(_heap.top()._id))
                {
                    _cancelledIds.erase(_heap.top()._id);
                    _heap.pop();
                    continue;
                }

                if (_heap.top()._expireTime > now)
                {
                    break;
                }

                auto entry = _heap.top();
                _heap.pop();
                expired.emplace_back(entry);

                if (entry._isRepeat)
                {
                    entry._expireTime = now + entry._interval;
                    _heap.push(std::move(entry));
                }
            }
        }

        for (auto& entry : expired)
        {
            auto task = std::make_shared<TimerCallbackTask>(entry._taskKey, std::move(entry._callback));
            TaskDispatcher::Singleton::GetInstance().Dispatch(task);
        }
    }
}
