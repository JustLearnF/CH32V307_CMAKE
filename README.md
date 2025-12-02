# Cmake管理CH32V307代码
此项目目的在于通过Cmake管理代码，减少重复编译，以及快速生成用于烧录的bin文件。结合Vscode进行代码编写，增强编程体验。
# 使用方法
1. 修改`CMake`目录下的toolchain.cmake中的SDK_ROOT和交叉编译工具的前缀  
2. 在`Code`目录下创建项目文件夹，在项目文件夹下创建`include source`两个目录，然后将`templates`目录下的CMakeLists.txt放在目录下  
3. 编译时执行`cmake -S. -Bbuild`生成编译规则，`cmake --build ./build`编译即可  
# 注
根目录下的`CMakeLists.txt`用于编译`CH32V307`的外设库，详细参考文件内容中的注释。
