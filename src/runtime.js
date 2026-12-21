import {V86} from 'v86';
const asset=p=>import.meta.env.BASE_URL+'runtime/'+p;
const quote=s=>"'"+s.replaceAll("'","'\\''")+"'";
const validName=s=>typeof s==='string'&&s.length>0&&s.length<=300&&!/[\\\x00-\x1f]/.test(s)&&s.split('/').every(part=>part&&part!=='.'&&part!=='..');
export class Runtime {
  constructor(onOutput,onStatus){
    this.output=onOutput; this.status=onStatus; this.vm=null; this.boot=null; this.ready=false; this.busy=false; this.tail=''; this.token=0; this.alive=true; this.decoder=new TextDecoder();
  }
  async start(){
    if(this.ready)return;
    if(this.boot)return this.boot;
    this.status('loading','Загрузка Linux и GCC…');
    this.boot=(async()=>{
      for(const path of ['kernel.bin','rootfs.cpio.gz']){
        const r=await fetch(asset(path),{method:'HEAD'});
        if(!r.ok||r.headers.get('content-type')?.includes('text/html'))throw Error('Образ Linux не собран. Выполните npm run runtime или дождитесь сборки GitHub Actions.');
      }
      if(!this.alive)throw Error('Запуск отменён');
      await new Promise((resolve,reject)=>{
        const timer=setTimeout(()=>reject(Error('Linux не загрузился за 240 секунд.')),240000);
        this.rejectBoot=error=>{clearTimeout(timer);reject(error);};
        const vm=this.vm=new V86({wasm_path:asset('v86.wasm'),memory_size:1536*1024*1024,vga_memory_size:2*1024*1024,bios:{url:asset('seabios.bin')},vga_bios:{url:asset('vgabios.bin')},bzimage:{url:asset('kernel.bin')},initrd:{url:asset('rootfs.cpio.gz')},cmdline:'console=ttyS0,115200 rdinit=/init loglevel=3 tsc=reliable mitigations=off random.trust_cpu=on',filesystem:{},autostart:true,disable_keyboard:true,disable_mouse:true});
        vm.add_listener('download-progress',p=>{if(p.total)this.status('loading','Загрузка Linux · '+Math.round(p.loaded/p.total*100)+'%');});
        vm.add_listener('emulator-ready',()=>this.status('loading','Запуск ядра Linux…'));
        vm.add_listener('download-error',()=>this.rejectBoot?.(Error('Не удалось скачать образ Linux.')));
        vm.add_listener('serial0-output-byte',byte=>{
          const char=this.decoder.decode(Uint8Array.of(byte),{stream:true});
          if(!char)return;
          this.output(char);this.tail=(this.tail+char).slice(-4096);
          if(!this.ready&&this.tail.includes('CAMPUS_MOUNT_FAILED'))this.rejectBoot?.(Error('Linux не смог подключить файловую систему 9p.'));
          if(!this.ready&&this.tail.includes('CAMPUS_READY')&&this.tail.includes('campus:')){
            clearTimeout(timer);this.ready=true;this.rejectBoot=null;this.status('ready','Linux готов');resolve();
          }
          if(this.pending&&this.tail.includes(this.pending.marker)){
            const match=this.tail.match(new RegExp(this.pending.marker+'([0-9]+)\\r?\\n'));
            if(match){const p=this.pending;this.pending=null;this.busy=false;this.status('ready','Код завершения: '+match[1]);p.resolve(Number(match[1]));}
          }
        });
      });
    })().catch(async err=>{this.status('error',err.message); await this.destroy(); throw err;});
    return this.boot;
  }
  send(data){if(this.ready)this.vm?.serial0_send(data);}
  async execute({files,lab,entry,mode,input='',loadOnly=false,multi=false}){
    await this.start();
    if(this.busy)throw Error('Дождитесь завершения текущей команды или остановите её.');
    if(files.some(f=>!validName(f.name)))throw Error('Имена файлов должны быть простыми, без разделителей каталогов.');
    if(!loadOnly&&!files.some(f=>f.name===entry))throw Error('Выберите существующий исходный файл.');
    const token='cp'+Date.now().toString(36)+ (++this.token);
    const dir='/workspace/'+lab.replace(/[^a-zA-Z0-9_-]/g,'-');
    const commands=['mkdir -p '+quote(dir),'cd '+quote(dir)];
    for(const [i,f] of files.entries()){
      const guest=token+'-'+i;
      await this.vm.create_file('/'+guest,new TextEncoder().encode(f.content));
      if(f.name.includes('/'))commands.push('mkdir -p '+quote(f.name.slice(0,f.name.lastIndexOf('/'))));
      commands.push('cp '+quote('/mnt/host/'+guest)+' '+quote(f.name)+' || exit 1');
    }
    const stdin=token+'-stdin';
    await this.vm.create_file('/'+stdin,new TextEncoder().encode(input));
    if(!loadOnly){
      if(mode==='cpp'){
        const sources=files.filter(f=>/\.(cpp|cc|cxx)$/i.test(f.name)&&(multi||f.name===entry)).map(f=>quote('./'+f.name));
        if(!sources.length)throw Error('Добавьте .cpp, .cc или .cxx файл.');
        commands.push('g++ -std=c++17 -Wall -Wextra '+sources.join(' ')+' -o /tmp/campus-program && /tmp/campus-program'+(input?' < '+quote('/mnt/host/'+stdin):''));
      } else if(mode==='python')commands.push('python3 '+quote('./'+entry)+(input?' < '+quote('/mnt/host/'+stdin):''));
      else if(mode==='shell')commands.push('bash '+quote('./'+entry)+(input?' < '+quote('/mnt/host/'+stdin):''));
      else throw Error('Для этой лабораторной доступны просмотр и скачивание материалов; исполняемого файла нет.');
    }
    const script=token+'.sh';
    await this.vm.create_file('/'+script,new TextEncoder().encode(commands.join('\n')+'\n'));
    const marker='CAMPUS_EXIT_'+token+'_';
    this.busy=true;this.status('running',loadOnly?'Загрузка файлов…':'Выполнение…');this.tail='';
    return new Promise((resolve,reject)=>{
      this.pending={marker,resolve,reject};
      // Split the marker in the echoed shell command to avoid matching input echo.
      this.send('cd '+quote(dir)+' 2>/dev/null || true; bash '+quote('/mnt/host/'+script)+'; rc=$?; cd '+quote(dir)+'; printf "\\n%s%s%d\\n" '+quote('CAMPUS_EXIT_')+' '+quote(token+'_')+' "$rc"\r');
    });
  }
  async retrieve(file){
    if(!validName(file))throw Error('Некорректное имя файла');
    await this.start(); if(this.busy)throw Error('Сначала завершите программу');
    const token='export'+Date.now().toString(36), marker='CAMPUS_EXIT_'+token+'_';
    this.busy=true;this.tail='';this.status('running','Чтение файла…');
    const code=await new Promise((resolve,reject)=>{this.pending={marker,resolve,reject};this.send('cp '+quote('./'+file)+' '+quote('/mnt/host/'+token)+'; rc=$?; printf "\\n%s%s%d\\n" '+quote('CAMPUS_EXIT_')+' '+quote(token+'_')+' "$rc"\r');});
    if(code!==0)throw Error('Не удалось прочитать файл Linux.');
    return this.vm.read_file('/'+token);
  }
  interrupt(){if(!this.ready)return; this.send("\x03"); if(this.pending){const p=this.pending;this.pending=null;this.busy=false;this.status("ready","Прервано");p.reject(Error("Выполнение прервано (Ctrl+C)."));}}
  async destroy(){this.alive=false;this.ready=false;this.busy=false;this.rejectBoot?.(Error('Запуск отменён'));this.rejectBoot=null;this.pending?.reject(Error('Linux остановлен'));this.pending=null;const vm=this.vm;this.vm=null;this.boot=null;if(vm)await vm.destroy();}
}
