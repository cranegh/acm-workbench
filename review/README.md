# 智能复题与个人错误库

在 Codex 打开 `acm-workbench` 根目录即可。平时用中文说就行，点名 `$acm-review` 或 `$acm-mistakes` 可以明确要用哪个技能。数据操作只需 Python 3.10 及以上的标准库。

## 先试一题

下面每行是一轮对话。先发第一行，等想过以后再选下一步。

```text
$acm-review 复习 ABC480 E，先只给题意
我想先枚举首项，给我一点提示
再提示一层
揭晓，顺便打开原来的题解
提示后想起来了
```

第一轮不展示算法、标签、源码、旧错误或题解。说出你的思路后，可以继续讨论。每次“提示”只展开一层，不会在提示用完时直接公布答案。看过思路也不自动给你评分。

| 你想做的事 | 可以这样说 |
| --- | --- |
| 抽一题 | `$acm-review 考我一道` |
| 只选有记录的题 | `$acm-review 从错误库里抽一道，别剧透` |
| 按主题复习 | `$acm-review 来一道标签是二分的题` |
| 继续、换题、暂停 | “继续上次那题”会重看题意。“换一道”保留原计划。“跳过”结束当前题，不算自评 |
| 指定题目 | `$acm-review 复习 ICPC 2026 第二场网络赛 K` |
| 收录新题 | `$acm-review 把刚才这题加进复题库，用我的思路分三层提示` |
| 只聊不记 | `$acm-review 临时考我这道题，不留记录` |
| 看安排 | `$acm-review 看看哪些题到期了，最近复习过什么` |

自带三张可直接复习的题卡，题号为 `abc475-e`、`abc480-e`、`icpc-2026-online2-k`。它们来自仓库公开题解，和个人错误记录相互独立。新题可以给题号、原题链接、题面或指定已有题解。题意不明确时再补充，不会自动给整个练习目录建卡。

### 下次抽到什么

有进行中的题时先续上。选新题时先看需要回顾的错误，再看其他到期题，最后看新题。优先复习逾期较久或多次复发的记录。没有到期题或新题时会显示下次日期，点名或说“提前复习”仍然可以做。

| 你的自评 | 下次复习 |
| --- | --- |
| 还没想通 | 1 天后 |
| 提示后想起来了 | 3 天后 |
| 独立想出来了 | 连续独立想起时依次为 7、14、30、60 天，之后保持 60 天 |

按北京时间的自然日计算。同一天反复点“独立想起”只算一天。还没想通或需要提示会重新累计独立次数。没有定时任务。自评只反映回忆情况，不记录或推断 OJ 的 AC、WA。你自己在 OJ 上做评测。

## 记一条有用的错误

题目和错处就够了。原因、实际改法、提醒和例子可以后来补。下面用已有网络赛 K 的复盘演示。命令中的 `m001` 表示第一次保存后返回的编号，实际使用时换成自己的编号。

```text
$acm-mistakes 记一下网络赛 K。查表漏了 else，没找到的键也被插进了 map，第二次再问就走错分支。标签用“实现”。
$acm-mistakes 给 m001 补一句提醒，查询写完想想同一个不存在的键再来一次会怎样。
$acm-mistakes 这个坑我又犯了，给 m001 记一次复发。
$acm-mistakes 只看实现类错误，找我反复犯的那几个。
$acm-review 从错误库里抽一道，先别说我错在哪。
```

- 同题不同错误可以分开记。重复发送同一题、相同错处不会增加次数，明确说“又犯了”才增加。补充和更正不会把一次经历算成两次。
- 即使没有完整题面，也可以先记错误。抽到时先问你记不记得当时的卡点。以后用同一题号补卡，原错误会自动关联。
- “归档 m001”会让这条错误退出错题筛选，保留历史。已有的独立题卡仍可正常复习。“恢复 m001”让它重新进入复习。“查看全部，包括归档”可以翻旧账。
- “赛前提醒我三件事”会依据真实记录给建议。“导出包含归档的错题本”生成一份本地 Markdown 快照。手改快照不改变原始记录。

## 数据放在哪里

公开题卡在 [cards.json](cards.json)。个人卡片、错误、当前题目、提示层数和自评历史存在本机 `review/local/state.json`，首次有需要时才创建。每次导出会在同一目录另存一份 Markdown。默认由 [Git 忽略规则](../.gitignore) 排除，**换电脑、删除仓库或清理忽略文件前，请单独备份整个 `review/local/`**。同一份仓库可在不同会话继续。普通维护和同步不会发布个人记录。

技能不自动运行解题代码，也不会从草稿、题解或聊天中的一句“WA 了”推断你希望记错。只想讲题时直接讨论，不需要填写记录。

## 也可以直接用命令行

在仓库根目录执行。以下命令按需单独运行，`note`、`card`、`repeat`、`rate` 等会保存个人记录。

```bash
python3 review/practice.py --help
python3 review/practice.py list
python3 review/practice.py pick abc480-e
python3 review/practice.py show
python3 review/practice.py hint
python3 review/practice.py reveal
python3 review/practice.py rate hint
python3 review/practice.py history
```

`rate` 参数是 `again`、`hint`、`solo`。`pick --change` 换题，`pick --early` 允许提前复习，`pick --tag 二分` 按标签筛选，`skip` 结束本轮。只有一张进行中的卡片，切换题目后从新题第一层开始，不会给上一题记成绩。

```bash
python3 review/practice.py note icpc-2026-online2-k '漏写 else' --why '未命中也发生了插入' --tag 实现
python3 review/practice.py edit m001 --remind '同一个未命中的键再查一次呢？'
python3 review/practice.py mistakes --problem icpc-2026-online2-k
python3 review/practice.py mistakes --tag 实现 --search '插入'
python3 review/practice.py repeat m001
python3 review/practice.py pick --mistakes
python3 review/practice.py archive m001
python3 review/practice.py restore m001
python3 review/practice.py mistakes --all --save
```

个人卡用稳定题号关联，`--hint` 和 `--tag` 可以重复。`card --replace` 会替换整张个人卡片的内容，历史与错误按原题号保留。

```bash
python3 review/practice.py card my-graph-01 \
  --question '给定一棵无权树，怎样找到距离最远的两个顶点？' \
  --hint '先从任意一点出发，最远点可能有什么性质？' \
  --hint '如果已经有了一个端点，另一个要怎么找？' \
  --answer '从任意点找最远点，再从它找最远点。' --tag 树
```

[返回仓库首页](../README.md) · [智能复题技能](../.agents/skills/acm-review/SKILL.md) · [错误库技能](../.agents/skills/acm-mistakes/SKILL.md)
