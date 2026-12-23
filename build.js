const fs=require('fs'),path=require('path'),cp=require('child_process');
const root=__dirname,out=path.join(root,'public');fs.mkdirSync(out,{recursive:true});
fs.copyFileSync(path.join(root,'index.html'),path.join(out,'index.html'));
const args=['mpc.cpp','-O3','-std=c++11','-s','WASM=1','-s','MODULARIZE=1','-s','EXPORT_NAME=createMpcModule','-s','ENVIRONMENT=web','-s','ALLOW_MEMORY_GROWTH=1','-s','EXPORTED_FUNCTIONS=["_mpc_step","_malloc","_free"]','-s','EXPORTED_RUNTIME_METHODS=["UTF8ToString","stringToUTF8","lengthBytesUTF8"]','-o','public/mpc.js'];
const run=cp.spawnSync('em++',args,{cwd:root,stdio:'inherit',shell:process.platform==='win32'});if(run.error||run.status!==0){console.error('WebAssembly build failed. Install and activate the Emscripten SDK so em++ is on PATH.');process.exit(run.status||1)}
