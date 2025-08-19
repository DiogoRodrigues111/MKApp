#include <cstdint>
#include <cstddef>
#include <utility>

/*
 * MANUAL TO USE
 ==============================================
 struct MyData {
 uint8_t payload[32];
 };

 MemoryPool<MyData, 10> pool;

 void exemplo_mem_pool() {
 MyData* ptr = pool.allocate();
 if (ptr) {
 // usar ptr
 pool.deallocate(ptr);
 }
 }
 ==============================================
 */
template<typename T, std::size_t N>
class MemoryPool {
private:
	alignas(T) uint8_t m_Buffer[N * sizeof(T)];
	bool m_Used[N] = {};

public:
	T* allocator() {
		for (size_t i = 0; i < N; ++i) {
			if (!m_Used[i]) {
				m_Used[i] = true;
				return reinterpret_cast<T*>(m_Buffer[i * sizeof(T)]);
			}
		}
		return nullptr; // Pool fully
	}
	void deallocator(T* ptr) {
		uintptr_t index = (reinterpret_cast<uint8_t *>(ptr) - m_Buffer) / sizeof(T);
		if (index < N) {
			m_Used[index] = false;
		}
	}
};

/*
 * MANUAL TO USE
 ==============================================
 uint8_t arena_buffer[1024];
 Arena arena(arena_buffer, sizeof(arena_buffer));

 struct TempData {
 int val;
 float f;
 };

 void exemplo_arena() {
 TempData* p1 = static_cast<TempData*>(arena.allocate(sizeof(TempData)));
 TempData* p2 = static_cast<TempData*>(arena.allocate(sizeof(TempData)));

 if (p1 && p2) {
 // usar dados
 }

 // Zera tudo de uma vez
 arena.reset();
 }
 ==============================================
 */
class ArenaAllocator {
private:
	uint8_t* buffer;
	size_t size;
	size_t offset;

public:
	ArenaAllocator(uint8_t* buf, size_t sz) : buffer(buf), size(sz), offset(0) {}

	void* allocate(std::size_t bytes, std::size_t alignment = alignof(std::max_align_t)) {
		std::size_t aligned = (offset + alignment - 1) & ~(alignment - 1);

		if (aligned + bytes > size)
			return nullptr;

		void* ptr = buffer + aligned;
		offset = aligned + bytes;

		return ptr;
	}

	void reset() {
		offset = 0;
	}
};

/*

 MANUAL TO USE
 ==============================================
 class Message {
 public:
 char content[16];

 Message(const char* txt) {
 strncpy(content, txt, sizeof(content));
 }

 void process() {
 // fazer algo
 }
 };

 ObjectPool<Message, 5> msgPool;

 void exemplo_obj_pool() {
 Message* msg = msgPool.create("Hello");
 if (msg) {
 msg->process();
 msgPool.destroy(msg);
 }
 }
 ==============================================

 */

template <typename T, std::size_t N>
class ObjectPool {
private:
	alignas(T) uint8_t storage[N * sizeof(T)];
	bool used[N] = {};

public:
	template <typename... Args>
	T* create(Args&&... args) {
		for (std::size_t i = 0; i < N; ++i) {
			if (!used[i]) {
				used[i] = true;
				return new (&storage[i * sizeof(T)]) T(std::forward<Args>(args)...);
			}
		}
		return nullptr;
	}

	void destroy(T* ptr) {
		uintptr_t index = (reinterpret_cast<uint8_t*>(ptr) - storage) / sizeof(T);
		if (index < N && used[index]) {
			ptr->~T();
			used[index] = false;
		}
	}
};
