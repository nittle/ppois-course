#!/usr/bin/env python3
"""Подсчёт статистики объектной модели lab3 по заголовкам."""
import os
import re
import json

INC = "include/warehouse"

CLASS_FILES = sorted(
    f for f in os.listdir(INC)
    if f.endswith(".h") and f not in ("exceptions.h", "wms.h")
)

classes = {}  # name -> dict(fields=[], methods=[], assoc=set())

def strip_comments(text):
    text = re.sub(r"//.*", "", text)
    text = re.sub(r"/\*.*?\*/", "", text, flags=re.S)
    # маркеры секций доступа выделяем в отдельные "объявления"
    text = re.sub(r"\b(public|protected|private)\s*:", r"\1;", text)
    return text

for fname in CLASS_FILES:
    path = os.path.join(INC, fname)
    text = strip_comments(open(path, encoding="utf-8").read())
    m = re.search(r"class\s+(\w+)(?:\s*:\s*public\s+([\w\s,]+))?\s*\{", text)
    if not m:
        continue
    cname = m.group(1)
    # тело класса
    start = text.index("{", m.start())
    depth, i = 0, start
    while i < len(text):
        if text[i] == "{":
            depth += 1
        elif text[i] == "}":
            depth -= 1
            if depth == 0:
                break
        i += 1
    body = text[start + 1:i]
    fields, methods, assoc = [], [], set()
    access = "private"  # по умолчанию в class
    for raw in body.split(";"):
        line = " ".join(raw.split())
        if not line:
            continue
        if line in ("public", "protected", "private"):
            access = line
            continue
        line = re.sub(r"^(public|protected|private)\s*", "", line).strip()
        if not line:
            continue
        if re.match(r"^(class|struct|using|friend|template)\b", line):
            continue
        if line.startswith("("):  # продолжение предыдущего объявления
            if methods and access in ("public", "protected"):
                methods[-1] += ";" + line
            continue
        if "(" in line:  # метод (объявление) или поле-функция
            if line.startswith("~"):
                continue
            sig = line
            # имя метода
            mm = re.search(r"(\w+)\s*\([^()]*\)(?:\s*const)?(?:\s*override)?(?:\s*=\s*0)?\s*$", sig)
            if not mm:
                continue
            name = mm.group(1)
            if name in ("if", "for", "while", "switch", "return"):
                continue
            if re.match(r"^(explicit|virtual)\s", line) and name == cname:
                continue  # конструктор
            if name == cname:
                continue  # конструктор
            if access in ("public", "protected"):
                methods.append(line)
        else:  # поле
            if re.search(r"[&*]?\s*\w+\s*(\[[^\]]*\])?$", line) and access in ("private", "protected"):
                fields.append(line)
    # ассоциации: все имена классов в тексте полей и методов
    joined = " ".join(fields + methods)
    classes[cname] = {
        "file": fname,
        "fields": fields,
        "methods": methods,
        "text": joined,
    }

# вторая проходка: ассоциации
names = set(classes)
for cname, info in classes.items():
    hits = set()
    for other in names:
        if other == cname:
            continue
        if re.search(r"\b" + other + r"\b", info["text"]):
            hits.add(other)
    info["assoc"] = hits

# исключения
exc_text = open(os.path.join(INC, "exceptions.h"), encoding="utf-8").read()
exceptions = re.findall(r"class\s+(\w+)\s*:\s*public\s+(\w+)", exc_text)

# итоги
n_classes = len(classes)
n_fields = sum(len(c["fields"]) for c in classes.values())
n_methods = sum(len(c["methods"]) for c in classes.values())
n_assoc = sum(len(c["assoc"]) for c in classes.values())
print(f"classes={n_classes} fields={n_fields} methods={n_methods} assoc_links={n_assoc}")
print(f"exceptions={len(exceptions)} (base={exceptions[0][0] if exceptions else '-'})")
print()
print("| Класс | Поля | Методы | Ассоциации (связанные классы) |")
print("|---|---|---|---|")
for cname in sorted(classes):
    c = classes[cname]
    a = ", ".join(sorted(c["assoc"])) or "—"
    print(f"| {cname} | {len(c['fields'])} | {len(c['methods'])} | {a} |")

print()
print("### Исключения")
for name, base in exceptions:
    print(f"- {name} : {base}")

# детали для README
print()
print("### ДЕТАЛИ")
for cname in sorted(classes):
    c = classes[cname]
    print(f"@@{cname}@@")
    print("F: " + "; ".join(c["fields"]))
    print("M: " + "; ".join(c["methods"]))
