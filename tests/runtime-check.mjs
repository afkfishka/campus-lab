import {V86} from 'v86';
import {resolve} from 'node:path';
import {readFile} from 'node:fs/promises';
const f=x=>({url:resolve('public/runtime/'+x)});
const vm=new V86({wasm_path:resolve('public/runtime/v86.wasm'),memory_size:1536*1024*1024,vga_memory_size:2*1024*1024,bios:f('seabios.bin'),vga_bios:f('vgabios.bin'),bzimage:f('kernel.bin'),initrd:f('rootfs.cpio.gz'),cmdline:'console=ttyS0,115200 rdinit=/init loglevel=3 tsc=reliable mitigations=off random.trust_cpu=on',filesystem:{},autostart:true,disable_keyboard:true});
let out='',sent=false, finished=false;
async function finish(code){if(finished)return;finished=true;clearTimeout(timer);await vm.destroy();process.exit(code)}
const timer=setTimeout(()=>{console.error('VM test timeout');finish(1)},240000);
vm.add_listener('serial0-output-byte',byte=>{
 if(finished)return;const c=String.fromCharCode(byte);process.stdout.write(c);out=(out+c).slice(-16000);
 if(!sent&&out.includes('CAMPUS_READY')&&out.includes('campus:')){
  sent=true;
  (async()=>{
   await vm.create_file('/main.cpp',await readFile('public/subjects/siaod/lab-01/main.cpp'));
   await vm.create_file('/input.txt',new TextEncoder().encode('5\n8 3 1 7 2\n'));
   await vm.create_file('/lab.sh',await readFile('public/subjects/os/lab-01/lab.sh'));
   await vm.create_file('/data.txt',new TextEncoder().encode('Linux\nBash\nCampus Lab\n'));
   vm.serial0_send('cd /workspace; cp /mnt/host/main.cpp /mnt/host/input.txt /mnt/host/lab.sh /mnt/host/data.txt .; g++ -std=c++17 main.cpp -o /tmp/test && /tmp/test < input.txt && bash lab.sh && printf "\\n%s%s\\n" TEST_ DONE\r');
  })().catch(e=>{console.error(e);finish(1)});
 }
 if(out.includes('\nTEST_DONE\r')){
  const pass=/[\r\n]1 2 3 7 8 \r\n/.test(out)&&out.includes('3 data.txt');
  console.log(pass?'\nPASS: actual Linux, 9p, GCC, input, Bash':'\nFAIL: unexpected guest output');
  finish(pass?0:1);
 }
});
