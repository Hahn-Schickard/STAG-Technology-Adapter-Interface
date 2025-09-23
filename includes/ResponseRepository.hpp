#ifndef __TECHNOLOGY_ADAPTER_RESPONSE_REPOSITORY_HPP
#define __TECHNOLOGY_ADAPTER_RESPONSE_REPOSITORY_HPP

#include <Information_Model/Callable.hpp>

#include <memory>
#include <stdexcept>
#include <variant>

namespace Technology_Adapter {

struct PromiseNotFound : public std::out_of_range {
  explicit PromiseNotFound(uintmax_t id)
      : out_of_range("Promised result buffer for call " + std::to_string(id) +
            " not found") {}
};

struct PromisedResponses {
  using Response =
      std::variant<Information_Model::DataVariant, std::exception_ptr>;

  virtual ~PromisedResponses() = default;

  virtual Information_Model::ResultFuture allocate() = 0;

  virtual Information_Model::ResultFuture allocate(
      const std::exception_ptr& exception) = 0;

  /**
   * @brief
   *
   * @throws PromiseNotFound - if given id does not point to a stored result
   * promise
   *
   * @param id
   * @param response
   */
  virtual void fullfill(uintmax_t id, const Response& response) = 0;
};

using PromisedResponsesPtr = std::shared_ptr<PromisedResponses>;

PromisedResponsesPtr makeResponseRepository();
} // namespace Technology_Adapter

#endif //__TECHNOLOGY_ADAPTER_RESPONSE_REPOSITORY_HPP
