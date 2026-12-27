"""Build a small offline deck from six tab-separated UTF-8 columns."""
import hashlib, json
from pathlib import Path
raw=Path("cards.tsv").read_text(encoding="utf-8-sig")
titles=[]
groups=[]
front=[]
answer=[]
for n,row in enumerate(raw.splitlines(),1):
    fields=row.split("\t")
    if len(fields)!=6 or not all(x.strip() for x in fields) or len(row.encode())>1500 or "\0" in row:
        raise ValueError(f"Invalid card on line {n}")
    title,word,meaning,pair,de,zh=fields
    if title not in titles: titles.append(title)
    groups.append(titles.index(title))
    front.append(word)
    answer.append("\n".join((meaning,"常用搭配",pair,"职场例句",de,zh)))
if not 1<=len(front)<=500 or len(titles)>24: raise ValueError("Expected 1–500 cards in 1–24 units")
out='#pragma once\n#define CAT_DECK "' + hashlib.sha256(raw.encode()).hexdigest()[:8] + '"\nnamespace wort {\n'
for k,v in [('groups',groups),('titles',titles+['全部单词']),('prompts',front),('answers',answer)]:
    t='unsigned char' if k=='groups' else 'const char*'
    out+=f'inline constexpr {t} {k}[]={{'+json.dumps(v,ensure_ascii=False)[1:-1]+'};\n'
Path('src/wort_index.hpp').write_text(out+'}\n',encoding='utf8')
