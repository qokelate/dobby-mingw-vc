

https://github.com/jmpews/Dobby.git


mw=x64 /data1/code/SCEngine/script/tools/cross4mw.sh \
-DMINGW64=1 -DCMAKE_SYSTEM_NAME=Windows -DCMAKE_SYSTEM_PROCESSOR=amd64 \
-DDOBBY_GENERATE_SHARED=0 -DFullFloatingPointRegisterPack=1 \
..


mw=x86 /data1/code/SCEngine/script/tools/cross4mw.sh \
-DMINGW32=1 -DCMAKE_SYSTEM_NAME=Windows -DCMAKE_SYSTEM_PROCESSOR=i386 \
-DDOBBY_GENERATE_SHARED=0 -DFullFloatingPointRegisterPack=1 \
..

-DMINGW32=1 -DCMAKE_SYSTEM_NAME=Windows -DCMAKE_SYSTEM_PROCESSOR=i386 -DDOBBY_GENERATE_SHARED=0 -DFullFloatingPointRegisterPack=1
-DMINGW64=1 -DCMAKE_SYSTEM_NAME=Windows -DCMAKE_SYSTEM_PROCESSOR=amd64 -DDOBBY_GENERATE_SHARED=0 -DFullFloatingPointRegisterPack=1


cp -fv ./builtin-plugin/SymbolResolver/libsymbol_resolver.a \
./external/logging/liblogging.a \
./external/misc-helper/libmisc_helper.a \
./external/xnucxx/libxnucxx.a \
./libdobby.a \
/Users/sma11case/Desktop/sma11case/code/SCEngine/submodule/3rd_librarys/mingw64/mingw64/libdobby/lib/






//source/TrampolineBridge/ClosureTrampolineBridge/x64/closure-bridge-x64.cc
void *get_closure_bridge()
{
	.........
	
	//在intercept_routing_common_bridge_handler()调用前需要修复参数
    {
      //取出跳板结构entry(函数参数2)
      //MOV RDX,QWORD PTR SS:[RSP+A0]
      __ EmitBuffer((void *)"\x48\x8B\x94\x24\xA0\x00\x00\x00", 8);

      //修正跳板(没明白代码逻辑，临时修复)
      //MOV RAX,QWORD PTR DS:[RDX]
      //MOV QWORD PTR SS:[RSP+A0],RAX
      __ EmitBuffer((void *)"\x48\x8B\x02", 3);
      __ EmitBuffer((void *)"\x48\x89\x84\x24\xA0\x00\x00\x00", 8);

      //取出上下文(函数参数1)
      //MOV RCX,RSP
      __ EmitBuffer((void *)"\x48\x89\xE1", 3);
    }
	
    // LABEL: call_bridge
    _ CallFunction(ExternalReference((void *)intercept_routing_common_bridge_handler));
	
	.........
}



//source/InterceptRouting/Routing/DynamicBinaryInstrument/dynamic-binary-instrument.cc
void DynamicBinaryInstrumentRouting::DispatchRouting() {
  auto entry = BuildDynamicBinaryInstrumentRouting();

  // generate relocated code which size == trampoline size
  entry->address = GenerateRelocatedCode(trampoline_buffer_->getSize());
}

