#include "ModelRepositoryInterface.hpp"

namespace Technology_Adapter {
using namespace Information_Model;
using namespace std;

struct DummyModelRepository : public ModelRepository {
  using Adder = function<bool(const DevicePtr&)>;
  using Remover = function<bool(const string&)>;

  DummyModelRepository(Adder adder, Remover remover)
      : adder_(move(adder)), remover_(move(remover)) {}

  ~DummyModelRepository() override = default;

  bool add(const DevicePtr& device) override {
    if (adder_) {
      return adder_(device);
    }
    return false;
  }

  bool remove(const string& device_id) override {
    if (remover_) {
      return remover_(device_id);
    }

    return false;
  }

private:
  Adder adder_;
  Remover remover_;
};

ModelRepositoryPtr makeDummyModelRepo(function<bool(const DevicePtr&)> adder,
    function<bool(const string&)> remover) {
  return make_shared<DummyModelRepository>(move(adder), move(remover));
}

} // namespace Technology_Adapter