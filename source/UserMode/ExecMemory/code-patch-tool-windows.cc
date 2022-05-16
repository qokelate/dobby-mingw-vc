#include "dobby_internal.h"

#include <windows.h>

using namespace zz;

PUBLIC MemoryOperationError CodePatch(void *address, uint8_t *buffer, uint32_t buffer_size) {

  {
    void*  PatchValue = buffer;
    SIZE_T PatchSize = buffer_size;
    SIZE_T PatchAddress = (SIZE_T)address;
    DWORD lpflOldProtect=0;
    SIZE_T wsz=0;
    auto hProcess = OpenProcess(PROCESS_ALL_ACCESS, FALSE, GetCurrentProcessId());
    VirtualProtectEx(hProcess,(LPVOID)PatchAddress,PatchSize,PAGE_EXECUTE_READWRITE,&lpflOldProtect);
    BOOL RET=WriteProcessMemory(hProcess,(LPVOID)PatchAddress, PatchValue , PatchSize, &wsz);
    VirtualProtectEx(hProcess,(LPVOID)PatchAddress,PatchSize,lpflOldProtect,&lpflOldProtect);
    LOG(0, "WriteProcessMemory(): address: %p, writen: %u, status: %s\n", address, wsz, (RET?"success":"failed"));
    if (RET && wsz == buffer_size)    return kMemoryOperationSuccess;
    return kMemoryOperationError;
  }


  DWORD oldProtect;
  int pageSize;

  // Get page size
  SYSTEM_INFO si;
  GetSystemInfo(&si);
  pageSize = si.dwPageSize;

  void *addressPageAlign = (void *)ALIGN(address, pageSize);

  if (!VirtualProtect(addressPageAlign, pageSize, PAGE_EXECUTE_READWRITE, &oldProtect))
    return kMemoryOperationError;

  memcpy(address, buffer, buffer_size);

  if (!VirtualProtect(addressPageAlign, pageSize, oldProtect, &oldProtect))
    return kMemoryOperationError;

  return kMemoryOperationSuccess;
}
