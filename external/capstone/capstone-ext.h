//
// Created by admin1 on 2021/9/1.
//

#ifndef DOBBY_EXTERNAL_CAPSTONE_CAPSTONE_EXT_H
#define DOBBY_EXTERNAL_CAPSTONE_CAPSTONE_EXT_H

extern "C" {
extern int cs_insn_len(void *code, size_t codelen, size_t insn_count);
}

#endif //DOBBY_EXTERNAL_CAPSTONE_CAPSTONE_EXT_H
