# 软件安全实验报告与笔记

**程序做决定时，依据的条件还成立吗？** 从 Linux 权限到数据库查询，这个问题贯穿了七次课程实验。

例如，一次借书请求查到「还有一本」，只说明查询那一刻的库存。要让两位读者中只有一位借到书，还要保证判断和扣减针对同一份状态。这也是下面第三篇笔记的起点。

## 实验报告

七份 PDF 按实验编号排列，每份一页。标明「原页摘录」或「原表」的部分来自原报告，其余为整理后的观察和说明。页码指向原报告。公开节选省略了个人信息、敏感数据、攻击代码和具体操作步骤。

| 报告 | PDF | 观察重点 |
| --- | --- | --- |
| Lab 01 | [环境变量与进程身份](reports/lab-01-linux-environment.pdf) | 父子进程的环境差异与程序映像替换 |
| Lab 02 | [栈内存保护机制](reports/lab-02-memory-safety.pdf) | 运行时检查与栈执行权限的区别 |
| Lab 03 | [文件访问与竞态条件](reports/lab-03-file-access.pdf) | 最小权限与内核检查的两组结果 |
| Lab 04 | [缓存访问时间测量](reports/lab-04-cache-timing.pdf) | 十轮原始测量和各列中位数 |
| Lab 05 | [格式化输出与输入边界](reports/lab-05-output-formatting.pdf) | 固定格式说明与数据参数的分工 |
| Lab 06 | [浏览器内容安全策略](reports/lab-06-browser-policy.pdf) | 三个页面的 CSP 对照 |
| Lab 07 | [数据库查询与参数绑定](reports/lab-07-query-binding.pdf) | 空结果与合法查询的双向验证 |

## 按问题阅读

| 问题 | 笔记 | 对应实验 |
| --- | --- | --- |
| 进程降权后，已经打开的文件还能写吗？ | [进程身份与最小权限](notes/linux-permissions.md) | 01 |
| 长度合法，为什么还要检查对象的生命周期？ | [内存边界与格式化输出](notes/memory.md) | 02、05 |
| 两次各自正确的库存检查，为什么会得到错误结果？ | [竞态条件与原子操作](notes/concurrency.md) | 03 |
| 计时结果有差异，能下什么结论？ | [CPU 缓存与测量误差](notes/measurement.md) | 04 |
| 同一个昵称写入数据库再显示到网页，分别要处理什么？ | [查询参数与网页输出](notes/web-data.md) | 06、07 |

## 一个可以运行的例子

[按字节范围复制字段](examples/copy_field.cpp) 展示了 C++17 中长度检查与数据所有权的关系。示例只依赖标准库，共 7 项检查，覆盖正常拷贝、空字段、越界请求和源对象销毁后的结果。

```sh
c++ -std=c++17 -Wall -Wextra -Wpedantic examples/copy_field.cpp -o copy_field
./copy_field
```

## 整理说明

笔记根据个人实验记录与复习材料重新编写，课程实验基于 Wenliang Du 的 SEED Labs。库存、昵称和日志等场景用来解释概念。C++ 练习为整理笔记时新增的示例。
