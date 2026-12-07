# DevHost

DevHost 是一个热重载游戏框架

进度
- [x] 创建host窗口
- [x] 用tcc内存模式实现热重载
    - [x] 遍历src文件进tcc
    - [x] inotify监听文件变动 
    - [ ] debounce
- [ ] 游戏框架和api设计
    - [ ] 设计api
    - [ ] 运行时sprite数据结构
- [ ] PX 像素画编辑器开发
    - [ ] 编辑器侧sprite数据结构
- [ ] shared pxa lib
    - [ ] PXA 资产格式设计
    - [ ] 资源序列化和读取
        - [ ] atlas打包逻辑

低优先级的todo
- [ ] 造arena轮子
- [ ] 跨平台的src监听
