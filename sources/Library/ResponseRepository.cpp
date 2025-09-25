#include "ResponseRepository.hpp"

#include <libcuckoo/cuckoohash_map.hh>

#include <future>
#include <unordered_map>
#include <variant>

namespace Technology_Adapter {
using namespace std;
using namespace Information_Model;

struct IdRepository {
  shared_ptr<uintmax_t> assignID() noexcept {
    auto id = make_shared<uintmax_t>(0);
    while (!ids_.try_emplace(*id, id).second) {
      (*id)++;
    }
    return id;
  }

  void freeIDs() noexcept {
    for (auto it = ids_.begin(); it != ids_.end();) {
      if (it->second.expired()) {
        it = ids_.erase(it);
      } else {
        ++it;
      }
    }
  }

private:
  unordered_map<uintmax_t, weak_ptr<uintmax_t>> ids_;
};

struct SimplePromisedResponses : public PromisedResponses {
  ~SimplePromisedResponses() override = default;

  ResultFuture promise() override {
    ids_.freeIDs();
    auto id = ids_.assignID();
    std::promise<DataVariant> result_promise{};
    ResultFuture result_future(id, result_promise.get_future());
    promises_.emplace(*id, move(result_promise));
    return result_future;
  }

  ResultFuture promise(const exception_ptr& exception) override {
    ids_.freeIDs();
    auto id = ids_.assignID();
    std::promise<DataVariant> result_promise{};
    ResultFuture result_future(id, result_promise.get_future());
    result_promise.set_exception(exception);
    return result_future;
  }

  bool fulfill(uintmax_t id, const Response& response) noexcept override {
    auto it = promises_.find(id);
    if (it != promises_.end()) {
      if (holds_alternative<DataVariant>(response)) {
        it->second.set_value(get<DataVariant>(response));
      } else {
        it->second.set_exception(get<exception_ptr>(response));
      }
      promises_.erase(it);
      return true;
    }
    return false;
  }

  void fulfillAll(const exception_ptr& exception) noexcept override {
    for (auto& [_, result_promise] : promises_) {
      result_promise.set_exception(exception);
    }
    promises_.clear();
  }

  size_t size() noexcept override { return promises_.size(); }

private:
  IdRepository ids_;
  unordered_map<uintmax_t, std::promise<DataVariant>> promises_;
};

struct ThreadsafePromisedResponses : public PromisedResponses {
  ~ThreadsafePromisedResponses() override = default;

  ResultFuture promise() override {
    ids_.freeIDs();
    auto id = ids_.assignID();
    std::promise<DataVariant> result_promise{};
    ResultFuture result_future(id, result_promise.get_future());
    promises_.insert(*id, move(result_promise));
    return result_future;
  }

  ResultFuture promise(const exception_ptr& exception) override {
    ids_.freeIDs();
    auto id = ids_.assignID();
    std::promise<DataVariant> result_promise{};
    ResultFuture result_future(id, result_promise.get_future());
    result_promise.set_exception(exception);
    return result_future;
  }

  bool fulfill(uintmax_t id, const Response& response) noexcept override {
    auto eraser = [&response](std::promise<DataVariant>& result_promise) {
      if (holds_alternative<DataVariant>(response)) {
        result_promise.set_value(get<DataVariant>(response));
      } else {
        result_promise.set_exception(get<exception_ptr>(response));
      }
      return true;
    };

    return promises_.erase_fn(id, eraser);
  }

  void fulfillAll(const exception_ptr& exception) noexcept override {
    auto lock = promises_.lock_table();
    for (auto& [_, result_promise] : lock) {
      result_promise.set_exception(exception);
    }
    lock.clear();
  }

  size_t size() noexcept override {
    auto lock = promises_.lock_table();
    return lock.size();
  }

private:
  IdRepository ids_;
  libcuckoo::cuckoohash_map<uintmax_t, std::promise<DataVariant>> promises_;
};

PromisedResponsesPtr makeResponseRepository(bool threadsafe) {
  if (threadsafe) {
    return make_shared<ThreadsafePromisedResponses>();
  } else {
    return make_shared<SimplePromisedResponses>();
  }
}
} // namespace Technology_Adapter