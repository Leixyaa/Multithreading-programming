#include<mutex>
#include<condition_variable>

class TokenManager {
 private:
  const int max_tokens_;
  std::mutex mtx_;
  int current_tokens_;
  std::condition_variable cv_;
  bool stopped_;

 public:
  TokenManager(int max_tokens) : max_tokens_(max_tokens), current_tokens_(0), stopped_(false) {}
  void addToken();
  bool consumeTokens(int n);
  ~TokenManager() = default;
  void Stop();
};

void TokenManager::addToken() {
  std::unique_lock<std::mutex> lock(mtx_);
  bool added = false;
  if (current_tokens_ < max_tokens_ && !stopped_) {
    current_tokens_++;
    added = true;
  };
  lock.unlock();
  if (added) cv_.notify_one();
}


bool TokenManager::consumeTokens(int n) {
  if (n > max_tokens_ || n <= 0) return false;
  std::unique_lock<std::mutex> lock(mtx_);
  cv_.wait(lock, [this, n]() {
    return current_tokens_ >= n || stopped_;
  });
  if (stopped_) return false;
  current_tokens_ -= n;
  return true;
}

void TokenManager::Stop() {
  std::unique_lock<std::mutex> lock(mtx_);
  stopped_ = true;
  lock.unlock();
  cv_.notify_all();
}