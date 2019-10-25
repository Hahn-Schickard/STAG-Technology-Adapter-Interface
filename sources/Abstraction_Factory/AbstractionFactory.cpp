#include "AbstractionFactory.hpp"

using namespace std;
using namespace Information_Model;
using namespace Information_Access_Manager;
using namespace Information_Model_Static_Part;

AbstractionFactory::AbstractionFactory(
    std::shared_ptr<
        Information_Model_Static_Part::BuildingAndRegistrationInterface>
        model_interface)
    : model_interface_(model_interface) {}

bool AbstractionFactory::buildNewDevice(const string &UNIQUE_ID,
                                        const string &NAME,
                                        const string &DESC) {
  if (model_interface_) {
    model_interface_->buildDeviceBase(UNIQUE_ID, NAME, DESC);
    return true;
  } else {
    return false;
  }
}

string AbstractionFactory::addDeviceElement(const string &NAME,
                                            const string &DESC,
                                            ElementType type) {
  if (model_interface_) {
    return model_interface_->buildDeviceElement(NAME, DESC, type);
  } else {
    return string();
  }
}

string AbstractionFactory::addDeviceElement(const string &GROUP_ID,
                                            const string &NAME,
                                            const string &DESC,
                                            ElementType type) {
  if (model_interface_) {
    return model_interface_->buildDeviceElement(GROUP_ID, NAME, DESC, type);
  } else {
    return string();
  }
}

shared_ptr<Device> AbstractionFactory::getDeviceFromBuilder() {
  if (model_interface_) {
    return move(model_interface_->getDevice());
  } else {
    return nullptr;
  }
}

bool AbstractionFactory::registerDeviceToModel(shared_ptr<Device> device) {
  if (model_interface_) {
    return model_interface_->registerDevice(move(device));
  } else {
    return false;
  }
}

bool AbstractionFactory::deregisterDeviceFromModel(const string &DEVICE_ID) {
  if (model_interface_) {
    return model_interface_->deregisterDevice(DEVICE_ID);
  } else {
    return false;
  }
}
