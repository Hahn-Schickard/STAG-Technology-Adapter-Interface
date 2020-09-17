#ifndef __TECHNOLOGY_ADAPTER_HPP
#define __TECHNOLOGY_ADAPTER_HPP

#include "BuildingAndRegistrationInterface.hpp"
#include "LoggerRepository.hpp"
#include "Stoppable.hpp"

#include <memory>

namespace Technology_Adapter {
/**
 * @brief TechnologyAdapter is used by Technolgoy Manager to start various data
 * producing technologies as their own seperate threads.
 *
 * This thread can stop itself by calling TechnologyAdapter::stop(), or receive
 * a call to this method from the Technolgoy Manager.
 *
 * Implementations of this class should be implemented with a mindset that the
 * process can receive a stop command at any point during the objects lifetime.
 *
 */
class TechnologyAdapter : public Stoppable {
public:
  TechnologyAdapter(const std::string &name)
      : Stoppable(), adapter_name_(name),
        building_and_registration_interface_(
            std::shared_ptr<Information_Access_Manager::
                                BuildingAndRegistrationInterface>()),
        adapter_logger_(HaSLL::LoggerRepository::getInstance().registerLoger(
            adapter_name_)) {
    adapter_logger_->log(HaSLL::SeverityLevel::TRACE,
                         "TechnologyAdapter::TechnologyAdapter({})",
                         adapter_name_);
  }

  virtual ~TechnologyAdapter() = default;

  const std::string getAdapterName() const { return adapter_name_; }

  /**
   * @brief Sets the Building And Registration Interface
   *
   * This method is called by the Technology Manager after a succesfully
   * Technology Adapter registration and in turn calls
   * TechnologyAdapter::interfaceSet() to signify, that a valid Building and
   * Registration Interface was set.
   *
   * @param building_and_registration_interface
   * @return true
   * @return false
   */
  bool setBuildingAndRegistrationInterface(
      std::shared_ptr<
          Information_Access_Manager::BuildingAndRegistrationInterface>
          building_and_registration_interface) {
    adapter_logger_->log(
        HaSLL::SeverityLevel::TRACE,
        "TechnologyAdapter::setBuildingAndRegistrationInterface()");
    if (!building_and_registration_interface_) {
      building_and_registration_interface_ =
          move(building_and_registration_interface);
      adapter_logger_->log(HaSLL::SeverityLevel::INFO,
                           "Building and Registration interface was set!");
      interfaceSet();
      return true;
    } else {
      adapter_logger_->log(
          HaSLL::SeverityLevel::WARNNING,
          "Building and Registration interface was already set previously!");
    }
    return false;
  }

  /**
   * @brief Returns a smart pointer to the Building and Registration Interface.
   *
   * Said pointer will contain valid data only after the implementation of this
   * class receives TechnologyAdapter::interfaceSet() method call, otherwise the
   * returned pointer will be empty
   *
   * @return
   * std::shared_ptr<Information_Access_Manager::BuildingAndRegistrationInterface>
   */
  std::shared_ptr<Information_Access_Manager::BuildingAndRegistrationInterface>
  getBuildingAndRegistrationInterface() {
    return building_and_registration_interface_;
  }

  void start() {
    adapter_logger_->log(HaSLL::SeverityLevel::INFO, "Started!");
    Stoppable::start();
  }

  void stop() {
    adapter_logger_->log(HaSLL::SeverityLevel::INFO,
                         "Received a stop command!");
    Stoppable::stop();
  }

  /**
   * @brief This method is called once a valid Building and Registration
   * Interface was set.
   *
   */
  virtual void interfaceSet() = 0;

private:
  std::string adapter_name_;
  std::shared_ptr<Information_Access_Manager::BuildingAndRegistrationInterface>
      building_and_registration_interface_;

protected:
  std::shared_ptr<HaSLL::Logger> adapter_logger_;
};
} // namespace Technology_Adapter
#endif //__TECHNOLOGY_ADAPTER_HPP