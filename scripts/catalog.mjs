import {readdir,readFile,writeFile} from 'node:fs/promises';
const root=new URL('../public/subjects/',import.meta.url);
const subjects=JSON.parse(await readFile(new URL('subjects.json',root),'utf8'));
for(const subject of subjects){
  subject.labs=[];
  for(const entry of await readdir(new URL(subject.id+'/',root),{withFileTypes:true})){
    if(!entry.isDirectory())continue;
    const base=subject.id+'/'+entry.name+'/';
    const dir=new URL(base,root);
    const lab=JSON.parse(await readFile(new URL('lab.json',dir),'utf8'));
    lab.id=subject.id+'/'+entry.name;
    lab.base='subjects/'+base;
    lab.files=(await readdir(dir,{withFileTypes:true})).filter(f=>f.isFile()&&f.name!=='lab.json').map(f=>f.name).sort();
    if(lab.entry&&!lab.files.includes(lab.entry))throw Error(lab.id+': missing entry');
    subject.labs.push(lab);
  }
  subject.labs.sort((a,b)=>a.number-b.number);
}
await writeFile(new URL('../public/catalog.json',import.meta.url),JSON.stringify(subjects,null,2));
