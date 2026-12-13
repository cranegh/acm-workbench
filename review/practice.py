#!/usr/bin/env python3
"""离线复题和个人错误库。只读写本目录的卡片与本地记录，不执行题目代码。"""
from __future__ import annotations

import argparse
import json
import os
import re
import sys
import tempfile
from collections import Counter, defaultdict
from datetime import date, datetime, timedelta, timezone
from pathlib import Path
from urllib.parse import urlsplit

ROOT = Path(__file__).resolve().parent
RATINGS = {"again": "还没想通", "hint": "提示后想起", "solo": "独立想起"}


def text(value):
    value = value.strip()
    if not value:
        raise argparse.ArgumentTypeError("请填写非空内容")
    return value


def key(value):
    value = re.sub(r"[\s_]+", "-", text(value).casefold())
    if not re.fullmatch(r"[\w][\w.-]{0,95}", value):
        raise argparse.ArgumentTypeError("题号请用字母、汉字、数字或短横线，如 abc480-e")
    return value


def parse(argv):
    parser = argparse.ArgumentParser(description=__doc__)
    sub = parser.add_subparsers(dest="cmd", required=True)

    def command(name, help_text):
        return sub.add_parser(name, help=help_text, description=help_text)

    def tags(p):
        p.add_argument("--tag", action="append", type=text, help="标签，可重复指定")

    def filters(p):
        p.add_argument("--mistakes", action="store_true", help="只选有未归档错误的题")
        p.add_argument("--tag", type=text, help="按题目或错误标签筛选")

    p = command("pick", "继续当前题，或选一道到期题、新题。点名可提前复习")
    p.add_argument("id", nargs="?", type=key)
    p.add_argument("--change", action="store_true", help="换一道，不记成绩")
    p.add_argument("--early", action="store_true", help="没有到期题时允许提前抽题")
    filters(p)
    filters(command("list", "查看题号与下次复习日，不显示答案"))
    command("show", "重看当前题意")
    command("hint", "仅展开下一层提示")
    command("reveal", "看思路、关联记录与题解链接")
    command("skip", "结束本次，不改变复习计划")
    p = command("rate", "自评本次回忆，记录下次复习日")
    p.add_argument("result", choices=RATINGS, help="again 没想通 / hint 提示后想起 / solo 独立想起")
    command("history", "查看最近十次自评和当时使用的提示数")
    p = command("card", "创建个人复题卡，更新已有私有卡片需 --replace")
    p.add_argument("id", type=key)
    p.add_argument("--question", type=text, required=True, help="无剧透题意")
    p.add_argument("--hint", action="append", type=text, help="每次添加一层提示")
    p.add_argument("--answer", type=text, help="揭晓时才读的关键思路")
    p.add_argument("--url", type=text, help="原题网址")
    p.add_argument("--replace", action="store_true", help="替换个人卡片内容，保留历史与错误记录")
    tags(p)

    for name, desc in (("note", "记一条真实错误，题目不在卡片中也可记"),
                       ("edit", "补充或更正已有错误记录")):
        p = command(name, desc)
        p.add_argument("id", type=key, help="note 用题号，edit 用错误编号")
        if name == "note":
            p.add_argument("what", type=text, help="当时错在哪儿")
        else:
            p.add_argument("--what", type=text)
        for field, detail in (("why", "原因"), ("fix", "改法"), ("remind", "下次提醒"),
                              ("example", "自己提供的例子或输入")):
            p.add_argument("--" + field, type=text, help=detail)
        tags(p)
    for name, desc in (("repeat", "明确记录同一错误又犯了一次"),
                       ("archive", "归档一条错误，保留记录"),
                       ("restore", "恢复归档，重新进入复题队列")):
        p = command(name, desc)
        p.add_argument("id", type=key, help="错误编号，如 m001")
    p = command("mistakes", "查看、搜索或导出个人错误库")
    p.add_argument("--all", action="store_true", help="含已归档")
    p.add_argument("--problem", type=key)
    p.add_argument("--tag", type=text)
    p.add_argument("--search", type=text, help="在错误详情中搜索")
    p.add_argument("--save", action="store_true", help="另存一份本地 Markdown 快照")
    return parser.parse_args(argv)


def load(path):
    return json.loads(path.read_text(encoding="utf-8-sig"))


def save(path, state):
    # 同目录原子替换。失败时保留旧记录，不将损坏的 JSON 当成空库。
    fd, temp = tempfile.mkstemp(dir=path.parent)
    try:
        with os.fdopen(fd, "w", encoding="utf-8", newline="\n") as f:
            json.dump(state, f, ensure_ascii=False, indent=2)
            f.write("\n")
            f.flush()
            os.fsync(f.fileno())
        os.replace(temp, path)
    finally:
        Path(temp).unlink(missing_ok=True)


def entries(state, pid):
    return [m for m in state["mistakes"] if m["problem"] == pid and not m["archived"]]


def deck(public, state):
    cards = public | state["cards"]
    for m in state["mistakes"]:
        if not m["archived"]:
            cards.setdefault(m["problem"], {})
    return cards


def queue(cards, state, args, today):
    choices = []
    grouped = defaultdict(list)
    for note in state["mistakes"]:
        if not note["archived"]:
            grouped[note["problem"]].append(note)
    recent = {pid: rank for rank, pid in enumerate(state["recent"], 1)}
    for pid, card in cards.items():
        errors = grouped[pid]
        if args.mistakes and not errors:
            continue
        tags = set(card.get("tags", []))
        for error in errors:
            tags.update(error["tags"])
        if args.tag and args.tag.casefold() not in {t.casefold() for t in tags}:
            continue
        last = state["plan"].get(pid, {})
        pending = any(m["pending"] for m in errors)
        due = today if pending else last.get("due", today)
        reason = "新记录" if pending else "新题" if not last else due
        # 到期错题 > 其他到期题 > 新题 > 提前复习。同级优先逾期久、重复多的题。
        order = 3 if due > today else 0 if errors else 1 if last else 2
        count = sum(len(m["dates"]) for m in errors)
        choices.append(((order, due, -count, recent.get(pid, 0)), pid, reason))
    return sorted(choices, key=lambda c: c[0])


def question(pid, card):
    prompt = card.get("question", "回忆一下这道题。题目让你求什么？当时你在哪一步卡住了？")
    return "\n".join(x for x in (pid, prompt, card.get("url")) if x)


def practice(args, state, cards, today):
    cmd = args.cmd
    current = state["active"]
    if cmd in ("pick", "list"):
        if cmd == "pick" and args.change and current and not (args.mistakes or args.tag):
            args.mistakes = current.get("mistakes", False)
            args.tag = current.get("tag")
        options = queue(cards, state, args, today)
        if cmd == "list":
            return "\n".join(f"{p}  {when}" for _, p, when in options) or "没有匹配的题。"
        if args.id:
            if args.change or args.tag or args.mistakes:
                raise ValueError("点名时不同时筛选或换题")
            if args.id not in cards:
                raise ValueError("还没有这张卡。可按题意用 card 加入，或先用 note 记录经历。")
            pid = args.id
        elif current and not (args.change or args.tag or args.mistakes):
            pid = current["id"]
        else:
            if args.change and current:
                options = [o for o in options if o[1] != current["id"]]
                # 换题时先轮换还没抽过的题，防止在两道高优先级题之间反复切换。
                options.sort(key=lambda o: (o[0][0] == 3, o[0][-1], o[0][0:3]))
            if not options:
                return "没有其他符合条件的题。当前进度未改变。"
            order, pid, when = options[0]
            if order[0] == 3 and not args.early:
                return f"没有到期题或新题。下次复习 {when}，也可以点名或加 --early。"
        if not current or pid != current["id"]:
            state["active"] = {"id": pid, "hints": 0, "revealed": False,
                               "memory_only": not cards[pid], "mistakes": args.mistakes, "tag": args.tag}
            state["recent"] = ([p for p in state["recent"] if p != pid] + [pid])[-50:]
        elif args.id or args.mistakes or args.tag:
            state["active"].update(mistakes=args.mistakes, tag=args.tag)
        return question(pid, cards[pid])

    if cmd == "history":
        return "\n".join(f"{r['day']}  {r['id']}  {RATINGS[r['result']]}  "
                         f"提示 {r['hints']} 层{'，看过思路' if r['revealed'] else ''}"
                         for r in state["history"][-10:][::-1]) or "还没有自评记录。"
    if not current:
        raise ValueError("没有进行中的复题，先用 pick 抽题。")
    pid = current["id"]
    card = cards.get(pid, {})
    if cmd == "show":
        return question(pid, card)
    if cmd == "skip":
        state["active"] = None
        return f"已跳过 {pid}，没有记录自评。"
    if cmd == "hint":
        hints = card.get("hints") or ["回忆当时的第一个想法。哪个条件或操作最容易被忽略？"]
        index = current["hints"]
        if index >= len(hints):
            return "暂时没有更多提示。想看思路时再说“揭晓”。"
        current["hints"] += 1
        return f"提示 {index+1}　{hints[index]}"
    if cmd == "reveal":
        current["revealed"] = True
        lines = [pid]
        if card.get("answer"):
            lines.append(card["answer"])
        for field, label in (("editorial", "题解"), ("source", "源码")):
            if field in card:
                lines.append(f"{label}  {card[field]}")
        lines.extend(detail(m) for m in entries(state, pid))
        if len(lines) == 1:
            lines.append("这张卡还没有记录思路。可以补上自己的关键观察。")
        return "\n\n".join(lines)
    if cmd != "rate":
        raise ValueError("未知复题操作")
    last = state["plan"].get(pid, {})
    streak = 0
    if args.result == "solo":
        # 同一天重复回忆不把间隔从一周直接推到两个月。
        streak = last.get("solo", 0) + (last.get("day") != today)
        streak = max(streak, 1)
    days = (7, 14, 30, 60)[min(streak, 4)-1] if streak else {"again": 1, "hint": 3}[args.result]
    due = (date.fromisoformat(today) + timedelta(days=days)).isoformat()
    state["history"].append({**current, "day": today, "result": args.result})
    state["plan"][pid] = {"due": due, "solo": streak, "day": today}
    for note in entries(state, pid):
        note["pending"] = False
    state["active"] = None
    return f"{pid}  {RATINGS[args.result]}。下次复习 {due}。"


FIELDS = {"what": "当时", "why": "原因", "fix": "改法", "remind": "下次提醒", "example": "例子"}


def detail(m):
    status = "已归档" if m["archived"] else "在复习"
    lines = [f"## {m['id']} · {m['problem']} · {status}",
             f"记录 {len(m['dates'])} 次，最近 {m['dates'][-1]}　{' / '.join(m['tags'])}"]
    for field, title in FIELDS.items():
        if field == "example" and m.get(field):
            lines.append("**例子**\n\n    " + m[field].replace("\n", "\n    "))
        elif m.get(field):
            lines.append(f"**{title}**　{m[field]}")
    return "\n\n".join(lines)


def mistakes(args, state, today, local):
    records = state["mistakes"]
    if args.cmd == "mistakes":
        result = []
        for m in records:
            if m["archived"] and not args.all:
                continue
            if args.problem and m["problem"] != args.problem:
                continue
            if args.tag and args.tag.casefold() not in {s.casefold() for s in m["tags"]}:
                continue
            if args.search and args.search.casefold() not in detail(m).casefold():
                continue
            result.append(m)
        if not result:
            return "没有匹配的错误记录。可以先记一条自己想回顾的经历。"
        result.sort(key=lambda m: (len(m["dates"]), m["dates"][-1], m["id"]), reverse=True)
        freq = Counter(tag for m in result for tag in m["tags"])
        header = f"# 个人错误库 · {len(result)} 条"
        if freq:
            header += "\n\n" + "　".join(f"{tag} {n} 条" for tag, n in freq.most_common())
        body = "\n\n".join([header] + [detail(m) for m in result])
        if args.save:
            # 每次导出单独的 Markdown 快照，不覆盖手动编辑过的笔记。
            file = local / ("错误库-" + datetime.now().strftime("%Y%m%d-%H%M%S-%f") + ".md")
            with file.open("x", encoding="utf-8", newline="\n") as f:
                f.write(body + "\n")
            return f"已导出到 review/local/{file.name}"
        return body

    if args.cmd in ("note", "edit"):
        if args.cmd == "note":
            record = {"id": f"m{len(records)+1:03}", "problem": args.id,
                      "dates": [today], "archived": False, "pending": True, "tags": []}
        else:
            record = dict(find(records, args.id))
        for field in FIELDS:
            if getattr(args, field) is not None:
                record[field] = getattr(args, field)
        if args.tag:
            record["tags"] = list(dict.fromkeys(args.tag))
        normalize = lambda s: "".join(s.split()).casefold()
        for old in records:
            if (old["id"] != record["id"] and old["problem"] == record["problem"]
                    and normalize(old["what"]) == normalize(record["what"])):
                return f"已有相同记录 {old['id']}，没有重复添加。可用 edit 补充或 repeat 记复发。"
        if args.cmd == "note":
            records.append(record)
        else:
            find(records, args.id).update(record)
        return f"已保存 {record['id']} · {record['problem']}。"

    record = find(records, args.id)
    if args.cmd == "repeat":
        record["dates"].append(today)
    record["archived"] = args.cmd == "archive"
    record["pending"] = not record["archived"]
    pid = record["problem"]
    if record["archived"] and (state["active"] or {}).get("id") == pid:
        # 仅错误回忆题失去最后一个活跃记录后，不能再继续抽取。
        if not entries(state, pid) and state["active"].get("memory_only"):
            state["active"] = None
    return f"{record['id']}  {'已归档' if record['archived'] else '已加入复习'}，累计 {len(record['dates'])} 次。"


def find(records, note_id):
    for m in records:
        if m["id"] == note_id:
            return m
    raise ValueError("没有此编号。请用 mistakes --all 查找。")


def update(args, state, public, local, today):
    if args.cmd == "card":
        if args.id in public:
            raise ValueError("这是自带卡片。请换一个个人题号，避免覆盖。")
        if args.id in state["cards"] and not args.replace:
            raise ValueError("已有同名个人卡片。确认替换内容时才加 --replace。")
        if args.url:
            url = urlsplit(args.url)
            if url.scheme not in ("http", "https") or not url.netloc:
                raise ValueError("原题链接应为 http 或 https 网址")
        state["cards"][args.id] = {"question": args.question, "hints": args.hint or [],
                                   "answer": args.answer, "url": args.url,
                                   "tags": list(dict.fromkeys(args.tag or []))}
        if (state["active"] or {}).get("id") == args.id:
            state["active"] = None
        return f"已保存本地卡片 {args.id}。"
    if args.cmd in ("mistakes", "note", "edit", "repeat", "archive", "restore"):
        return mistakes(args, state, today, local)
    return practice(args, state, deck(public, state), today)


def run(argv=None, root=ROOT, day=None):
    args = parse(argv)
    today = (day or datetime.now(timezone(timedelta(hours=8))).date()).isoformat()
    public = load(root / "cards.json")
    local = root / "local"
    path = local / "state.json"
    if local.is_symlink() or path.is_symlink():
        raise ValueError("个人目录或数据文件是符号链接，已停止，避免读写仓库外的记录。")
    readonly = args.cmd in ("show", "list", "history") or (args.cmd == "mistakes" and not args.save)
    lock = None
    try:
        if not readonly:
            local.mkdir(exist_ok=True, mode=0o700)
            # 即使切回尚未包含根忽略规则的分支，个人数据也继续被忽略。
            try:
                with (local / ".gitignore").open("x", encoding="utf-8") as f:
                    f.write("*\n")
            except FileExistsError:
                pass
            try:
                lock = (local / ".writing").open("x", encoding="utf-8")
            except FileExistsError:
                raise ValueError("记录正在写入。若之前意外退出，请确认没有其他会话写入后再清理 review/local/.writing。") from None
        initial = {"version": 1, "cards": {}, "mistakes": [], "plan": {},
                   "active": None, "history": [], "recent": []}
        state = load(path) if path.exists() else initial.copy()
        if not isinstance(state, dict) or state.get("version") != 1 or not initial.keys() <= state.keys():
            raise ValueError("无法识别个人记录的版本或结构。原文件未覆盖。")
        before = json.dumps(state, ensure_ascii=False)
        result = update(args, state, public, local, today)
        if not readonly and before != json.dumps(state, ensure_ascii=False):
            save(path, state)
        return result
    finally:
        if lock is not None:
            lock.close()
            (local / ".writing").unlink(missing_ok=True)


if __name__ == "__main__":
    try:
        print(run())
    except (OSError, ValueError, TypeError, KeyError, IndexError, AttributeError) as exc:
        print(f"未完成。{exc}", file=sys.stderr)
        sys.exit(1)
