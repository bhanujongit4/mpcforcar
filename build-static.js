const fs=require('fs'),path=require('path');
const root=__dirname,out=path.join(root,'public');
fs.mkdirSync(out,{recursive:true});
for(const file of ['index.html','mpc.js','mpc.wasm']){
  const source=path.join(root,file==='index.html'?file:path.join('public',file));
  const target=path.join(out,file);
  if(source!==target)fs.copyFileSync(source,target);
  if(!fs.existsSync(target))throw new Error(`Missing deployment asset: ${target}`);
}
console.log('Static Vercel output ready in public/.');
