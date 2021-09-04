#include "platform_macro.h"
#if defined(TARGET_ARCH_IA32)

#include "dobby_internal.h"

#include "core/modules/assembler/assembler-ia32.h"

#include "TrampolineBridge/ClosureTrampolineBridge/AssemblyClosureTrampoline.h"

using namespace zz;
using namespace zz::x86;

ClosureTrampolineEntry *ClosureTrampoline::CreateClosureTrampoline(void *carry_data, void *carry_handler) {
  ClosureTrampolineEntry *entry = nullptr;
  entry = new ClosureTrampolineEntry;

  AssemblyCodeChunk *cchunk = MemoryArena::AllocateCodeChunk(32);
  if (cchunk == nullptr) {
    return NULL;
  }

#define _ turbo_assembler_.
#define __ turbo_assembler_.GetCodeBuffer()->
  TurboAssembler turbo_assembler_(cchunk->address);

  int32_t offset = (int32_t)get_closure_bridge() - ((int32_t)cchunk->address + 18);

  //sub操作前需要先备份标志位!!!
  char *pushfd = (char *)"\x9c";
  char *popfd = (char *)"\x9d";
  __ EmitBuffer(pushfd, 1);
  __ EmitBuffer((void *)"\x8F\x44\x24\xD8", 4); //把标志位放到合适位置（方便在跳板中取出）
  offset -= 5; //PUSHFD 占用1+4字节，需要修正

  _ sub(esp, Immediate(4, 32));
  _ mov(Address(esp, 4 * 0), Immediate((int32_t)entry, 32));
  _ jmp(Immediate(offset, 32));

  entry->address = (void *)cchunk->raw_instruction_start();
  entry->size = cchunk->raw_instruction_size();
  entry->carry_data = carry_data;
  entry->carry_handler = carry_handler;

  CodeBufferBase *buffer = reinterpret_cast<CodeBufferBase *>(turbo_assembler_.GetCodeBuffer());
  CodePatch(cchunk->address, (uint8_t *)buffer->getRawBuffer(), buffer->getSize());

  return entry;
}

#endif