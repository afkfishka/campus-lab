"""Pack Alpine rootfs into a compressed Linux newc initramfs (no cpio dependency)."""
import gzip, os, stat, sys, shutil
from pathlib import Path
root, dest = map(Path, sys.argv[1:3])
dest.mkdir(parents=True, exist_ok=True)
shutil.copyfile(root/'boot/vmlinuz-virt', dest/'kernel.bin')
shutil.copyfile(Path(__file__).with_name('guest-init'), root/'init')
os.chmod(root/'init', 0o755)
skip={'boot','dev','proc','sys','run','tmp','var/cache/apk'}
with gzip.open(dest/'rootfs.cpio.gz','wb',compresslevel=5) as out:
    def emit(name, mode, size=0, source=None, payload=None):
        data=name.encode()+b'\0'
        header='070701'+''.join(f'{v:08x}' for v in (emit.inode,mode,0,0,1,0,size,0,0,0,0,len(data),0))
        emit.inode+=1
        out.write(header.encode()); out.write(data); out.write(b'\0'*(- (110+len(data))%4))
        if source:
            with open(source,'rb') as f: shutil.copyfileobj(f,out)
        elif payload: out.write(payload)
        out.write(b'\0'*(-size%4))
    emit.inode=1
    for current, dirs, files in os.walk(root,followlinks=False):
        for name in sorted(dirs+files):
            p=Path(current)/name; rel=p.relative_to(root).as_posix()
            if rel in skip:
                if name in dirs: dirs.remove(name)
                continue
            st=p.lstat()
            if stat.S_ISLNK(st.st_mode):
                payload=os.readlink(p).encode(); emit(rel,st.st_mode,len(payload),payload=payload)
            elif stat.S_ISDIR(st.st_mode): emit(rel,st.st_mode)
            elif stat.S_ISREG(st.st_mode): emit(rel,st.st_mode,st.st_size,source=p)
    for name in ('dev','proc','sys','run','tmp'): emit(name,stat.S_IFDIR|0o755)
    emit('TRAILER!!!',0)
print('Runtime packed:',dest)
