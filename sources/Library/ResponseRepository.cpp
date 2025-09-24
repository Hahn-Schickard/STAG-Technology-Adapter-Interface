#include "ResponseRepository.hpp"

#include <libcuckoo/cuckoohash_map.hh>

#include <future>
#include <unordered_map>
#include <variant>

namespace Technology_Adapter {
using namespace std;
using namespace Information_Model;

struct IdRepository {
  shared_ptr<uintmax_t> assignID() {
    auto id = make_shared<uintmax_t>(0);
    while (!ids_.try_emplace(*id, id).second) {
      (*id)++;
    }
    return id;
  }

  void freeIDs() {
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

struct PromisedResponsesImpl : public PromisedResponses {
  ~PromisedResponsesImpl() override = default;

  ResultFuture allocate() override {
    ids_.freeIDs();
    auto id = ids_.assignID();
    promise<DataVariant> result_promise{};
    ResultFuture result_future(id, result_promise.get_future());
    promises_.insert(*id, move(result_promise));
    return result_future;
  }

  Information_Model::ResultFuture allocate(
      const exception_ptr& exception) override {
    ids_.freeIDs();
    auto id = ids_.assignID();
    promise<DataVariant> result_promise{};
    ResultFuture result_future(id, result_promise.get_future());
    result_promise.set_exception(exception);
    return result_future;
  }

  void fulfill(uintmax_t id, const Response& response) override {
    auto eraser = [&response](std::promise<DataVariant>& result_promise) {
      if (holds_alternative<DataVariant>(response)) {
        result_promise.set_value(get<DataVariant>(response));
      } else {
        result_promise.set_exception(get<exception_ptr>(response));
      }
      return true;
    };

    if (!promises_.erase_fn(id, eraser)) {
      throw PromiseNotFound(id);
    }
  }

private:
  IdRepository ids_;
  libcuckoo::cuckoohash_map<uintmax_t, promise<DataVariant>> promises_;
};

PromisedResponsesPtr makeResponseRepository() {
  return make_shared<PromisedResponsesImpl>();
}
} // namespace Technology_Adapter