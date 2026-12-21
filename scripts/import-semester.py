#!/usr/bin/env python3
"""Import the original third-semester repository without rewriting student files."""
from __future__ import annotations
import json
import re
import shutil
import sys
from pathlib import Path

src = Path(sys.argv[1]).resolve()
dest = Path(__file__).resolve().parents[1] / 'public' / 'subjects'
if not (src / 'СИАоД').is_dir() or not (src / 'ПрПоПр').is_dir() or not (src / 'ОС').is_dir():
    raise SystemExit('Not a complete nvsu-semester-3 repository')
counters = {}

def copy(source: Path, target: Path):
    target.parent.mkdir(parents=True, exist_ok=True)
    shutil.copy2(source, target)
    counters['files'] = counters.get('files', 0) + 1
    counters['bytes'] = counters.get('bytes', 0) + source.stat().st_size

def create_lab(subject: str, folder: str, title: str, label: str, sources: list[tuple[Path, Path]], engine: str, entry: str, description: str, number: int, limitations: str = ''):
    lab_dir = dest / subject / folder
    if lab_dir.exists():
        shutil.rmtree(lab_dir)
    lab_dir.mkdir(parents=True)
    for original, relative in sources:
        copy(original, lab_dir / relative)
    manifest = {
        'number': number, 'label': label, 'title': title, 'description': description,
        'entry': entry, 'engine': engine, 'source': 'afkfishka/nvsu-semester-3',
        'limitations': limitations, 'imported': True,
    }
    (lab_dir / 'lab.json').write_text(json.dumps(manifest, ensure_ascii=False, indent=2) + '\n', encoding='utf-8')
    counters['labs'] = counters.get('labs', 0) + 1

def original_files(directory: Path):
    return sorted((p, p.relative_to(directory)) for p in directory.rglob('*') if p.is_file())

def num(folder: str) -> int:
    match = re.search(r'(?:№|LX)(\d+)', folder)
    return int(match.group(1)) if match else 0

for laboratory in sorted((p for p in (src / 'СИАоД').iterdir() if p.is_dir()), key=lambda p: p.name):
    cpp_files = sorted(laboratory.rglob('*.cpp'))
    for idx, cpp in enumerate(cpp_files, 1):
        tasks_dir = cpp.parent
        sources = original_files(tasks_dir)
        numlab = num(laboratory.name)
        title = laboratory.name + (' · ' + tasks_dir.name if tasks_dir != laboratory else '')
        create_lab('siaod', f'import-lab-{numlab:02d}-task-{idx:02d}', title,
                   f'№{numlab}.{idx}', sources, 'cpp', cpp.name,
                   'Оригинальные файлы C++ и проект Code::Blocks из nvsu-semester-3', numlab)

os_root = src / 'ОС'
os_labs = [p for p in os_root.iterdir() if p.is_dir()]
os_labs.sort(key=lambda p: (0 if 'LX' in p.name else 1, num(p.name), p.name))
for idx, folder in enumerate(os_labs, 1):
    files = original_files(folder)
    scripts = [rel for p, rel in files if rel.suffix.lower() == '.sh']
    is_windows = 'Windows' in folder.name or any(rel.suffix.lower() == '.cmd' for _, rel in files)
    entry = scripts[0].as_posix() if scripts else ''
    engine = 'shell' if scripts else 'none'
    limitation = ('Windows CMD — просмотр и скачивание; Linux не запускает .cmd.' if is_windows else
                  'Отчёт и материалы: выполнение в Alpine Linux не эквивалентно Linux Mint/Ubuntu и VirtualBox.' if not scripts else
                  'Некоторые команды могут требовать systemd, cron, сетевого доступа или прав установленной ОС.')
    match = re.search(r'LX\d+(?:\.\d+)?|№\d+', folder.name)
    label = match.group(0) if match else f'ОС-{idx}'
    create_lab('os', f'import-os-{idx:02d}', folder.name, label, files, engine, entry,
               'Оригинальный отчёт, исходники и материалы', idx, limitation)

prog_root = src / 'ПрПоПр'
shared_report = prog_root / 'Отчёт по лабораторным №10–12.docx'
for folder in sorted((p for p in prog_root.iterdir() if p.is_dir()), key=lambda p: num(p.name)):
    number = num(folder.name)
    files = original_files(folder)
    if number in (10, 11, 12) and shared_report.is_file():
        files.append((shared_report, Path(shared_report.name)))
    py = [rel for p, rel in files if rel.suffix.lower() == '.py']
    engine = 'python' if py else 'none'
    entry = py[0].as_posix() if py else ''
    limitation = ('Часть работ требует matplotlib, pygame, scikit-learn, sympy или folium. '
                  'Эти библиотеки и графические окна не включены в браузерную Linux-среду; '
                  'исходники и отчёты доступны для просмотра и экспорта.')
    create_lab('prpopr', f'import-lab-{number:02d}', folder.name, f'№{number}', files,
               engine, entry, 'Python 3 · оригинальные файлы лабораторной', number, limitation)

for subject, directory in [('siaod', src / 'СИАоД'), ('os', os_root), ('prpopr', prog_root)]:
    for p in directory.iterdir():
        if p.is_file() and p.suffix.lower() not in ('.docx', '.db'):
            copy(p, dest / subject / '_reference' / p.name)

print('Imported', counters.get('labs', 0), 'labs,', counters.get('files', 0), 'files,', round(counters.get('bytes', 0)/1024/1024, 1), 'MiB')
