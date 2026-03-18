#include <memory>
#include <chrono>
#include <thread>
#include <atomic>
#include <functional>

#include "TokenManager.h"


class TokenConsumer {
 private:
  std::shared_ptr<TokenManager> token_manager_;
  std::thread cons_thread;
  std::atomic<bool> running_ = false;
  std::function<void(bool)> callback_; 
  const int token_per_consume_;
  const int max_consume_count_;
  int consume_count_ = 0;

  std::chrono::steady_clock::time_point start_time_;
  std::chrono::steady_clock::time_point end_time_;

 public:
  TokenConsumer(std::shared_ptr<TokenManager> token_manager, 
                int token_per_consume, 
                int max_consume_time, 
                std::function<void(bool)> callback)
    : token_manager_(token_manager),
      token_per_consume_(token_per_consume), 
      max_consume_count_(max_consume_time),
      callback_(callback) {}

  void start();
  void stop();
  long long duration_time();
  ~TokenConsumer();
};

void TokenConsumer::start() {
  if (cons_thread.joinable()) return;
  running_ = true;  
  cons_thread = std::thread([this]() {
    start_time_ = std::chrono::steady_clock::now();
    while (running_.load()) {
      if (consume_count_ >= max_consume_count_) {
        break;
      }
      bool success = token_manager_->consumeTokens(token_per_consume_);
      if (!success) break;
      consume_count_++;
      if (callback_)
        callback_(success);
    }
    end_time_ = std::chrono::steady_clock::now();
    running_ = false;
  });
}

void TokenConsumer::stop() {
  running_ = false;
  if (cons_thread.joinable()) {
    cons_thread.join();
  }
}

long long TokenConsumer::duration_time() {
  if (running_.load()) return -1;
  return std::chrono::duration_cast<std::chrono::milliseconds> (end_time_ - start_time_).count();
}

TokenConsumer::~TokenConsumer() {
  stop();
}