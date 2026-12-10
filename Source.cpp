#include <vector>
#include <utility>

template <typename T>
void move_vectors(std::vector<T>& src, std::vector<T>& dst) {
    dst = std::move(src);
}
