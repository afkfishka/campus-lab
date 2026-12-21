import {readdir,readFile,writeFile} from 'node:fs/promises';
const root=new URL('../public/subjects/',import.meta.url);
const subjects=JSON.parse(await readFile(new URL('subjects.json',root),'utf8'));
async function deepFiles(dir,prefix=''){
  const out=[];
  for(const entry of await readdir(dir,{withFileTypes:true})){
    const name=prefix+entry.name;
    if(entry.isDirectory())out.push(...await deepFiles(new URL(encodeURIComponent(entry.name)+'/',dir),name+'/'));
    else if(entry.isFile()&&name!=='lab.json')out.push(name);
  }
  return out.sort((a,b)=>a.localeCompare(b,'ru'));
}
for(const subject of subjects){
  subject.labs=[];
  for(const entry of await readdir(new URL(subject.id+'/',root),{withFileTypes:true})){
    if(!entry.isDirectory())continue;
    const base=subject.id+'/'+entry.name+'/';
    const dir=new URL(base,root);
    let lab;
    try{lab=JSON.parse(await readFile(new URL('lab.json',dir),'utf8'))}catch(e){if(e.code==='ENOENT')continue;throw e;}
    lab.id=subject.id+'/'+entry.name;
    lab.base='subjects/'+base;
    lab.files=await deepFiles(dir);
    if(lab.entry&&!lab.files.includes(lab.entry))throw Error(lab.id+': missing entry '+lab.entry);
    subject.labs.push(lab);
  }
  subject.labs.sort((a,b)=>a.number-b.number||(a.label||'').localeCompare(b.label||'', 'ru'));
}
await writeFile(new URL('../public/catalog.json',import.meta.url),JSON.stringify(subjects,null,2));
