
#include "CHeapManager.h"


size_t CHeapManager::AllocMemory = 0;
size_t CHeapManager::AllocCount = 0;
void* operator new(std::size_t size)
{
	CHeapManager::AllocMemory+=size;
	CHeapManager::AllocCount++;
	return std::malloc(size);
}

void operator delete(void* ptr) noexcept
{
	CHeapManager::AllocCount--;
	free(ptr);
}
void operator delete(void* ptr, size_t size) noexcept
{
	CHeapManager::AllocMemory-=size;
	CHeapManager::AllocCount--;
	free(ptr);
}