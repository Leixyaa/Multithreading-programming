#include <thread>
#include <chrono>
#include <atomic>
#include <memory>

#include "TokenManager.h"

class TokenProducer {
 private:
  std::shared_ptr<TokenManager> token_manager_;
  std::thread prod_thread_;
  std::atomic<bool> running_ = false;

 public:
  TokenProducer(std::shared_ptr<TokenManager> token_manager) : token_manager_(token_manager) {} 
  void start();
  void stop();
  ~TokenProducer() { stop(); };
};

void TokenProducer::start() {
  if (prod_thread_.joinable()) return;
  running_ = true;
  prod_thread_ = std::thread([this]() {
    while (running_.load()) {
      token_manager_->addToken();
      std::this_thread::sleep_for(std::chrono::milliseconds(500));
    }
  });
}

void TokenProducer::stop() {
  running_ = false;
  if (prod_thread_.joinable()) {
    prod_thread_.join();
  }
}