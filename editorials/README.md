# 我的题解

想自己再做一遍时，在仓库根目录发 `$acm-review 考我一道旧题`。先看题意，需要时再要提示。[复题与错误库用法](../review/README.md)

- [ICPC 网络赛 K · MEX 候选压缩与复盘](icpc-2026-online2-K.md) · `icpc-2026-online2-k`
- [ABC475 E · Quiz Competition — Trie](abc475-E.md) · `abc475-e`
- [ABC480 E · 固定首项与长度，二分公差](abc480-E.md) · `abc480-e`

## 口述示例

我决定写哪道题，直接把思路讲给 [`$acm-writeup`](../.agents/skills/acm-writeup/SKILL.md)。题意已经明确时，可以只讲最想写清楚的那一步。

**我的说法**

> 直接乘可能爆 long long。我是拿 n 去除第一项，再除第二项，一直除，最后还有 1 或者更多就行。这里每次都向下取整，帮我解释一下为什么没关系。

**整理后的段落**

设数列各项为正整数 $x_1,\ldots,x_k$。要判断它们的乘积是否超过 $n$，可以从 $r_0=n$ 开始，依次令 $r_i=\lfloor r_{i-1}/x_i\rfloor$。

为什么中间舍去余数不会影响判断？对正整数 $a,b$，设 $n=qab+s$，其中 $0\le s<ab$。先除以 $a$ 并向下取整，得到 $qb+\lfloor s/a\rfloor$。由于 $0\le\lfloor s/a\rfloor<b$，再除以 $b$ 并向下取整，结果恰好是 $q$。因此

$$
\left\lfloor\frac{\lfloor n/a\rfloor}{b}\right\rfloor
=\left\lfloor\frac{n}{ab}\right\rfloor.
$$

反复使用这个等式可得 $r_k=\lfloor n/(x_1\cdots x_k)\rfloor$。于是 $r_k\ge 1$ 当且仅当乘积不超过 $n$，整个过程都无需直接计算乘积。

---

## 草稿与保存

- “参考 `editorials/abc480-E.md`，先给我一版草稿。”只在聊天里看，提到路径不代表要改文件。
- “保留我的第一段，第二段只补公式。”只修订指定部分。分段讲完可以直接说“就这些，帮我成稿”。
- “把这版存进仓库。”沿用题号和已有文章，新增或改名时按需更新目录。也可以说“直接写入这个文件，其他不动”，这时不改目录。

写作不读取私人复习记录，也不自动提交、推送、建卡或记错。
