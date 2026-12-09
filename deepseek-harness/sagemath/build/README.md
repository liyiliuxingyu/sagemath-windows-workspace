# 从零重建 SageMath Windows 完全体（参考步骤）

本文件记录制作过程，便于在其他 Windows 机器上重建。**日常使用不需要看本文件。**

## 0. 前置条件

- Windows 10 1809+/Windows 11 x64，管理员权限，可访问互联网（或已缓存下列文件）；
- 硬件虚拟化（VT-x/AMD-V）已在 BIOS 开启；
- 磁盘空余 >= 12 GB；内存 >= 4 GB（建议 8 GB）。

## 1. 下载（约 1.9 GB）

| 文件 | 来源 | 大小 |
| --- | --- | --- |
| VirtualBox-6.1.50-161033-Win.exe | download.virtualbox.org/virtualbox/6.1.50/ 或 TUNA 镜像 mirrors.tuna.tsinghua.edu.cn/virtualbox/6.1.50/ | 107 MB |
| jammy-server-cloudimg-amd64.vmdk | cloud-images.ubuntu.com/jammy/current/ 或 mirrors.tuna.tsinghua.edu.cn/ubuntu-cloud-images/jammy/current/ | 666 MB |
| SageMath-10.9-x86_64.AppImage | github.com/3-manifolds/sage_appimage/releases/tag/v10.9.1 | 1129 MB |
| OpenSSH-Win64.zip | github.com/PowerShell/Win32-OpenSSH/releases | 6 MB |

国内直连 GitHub 很慢时，AppImage 可用代理：https://gh-proxy.com/ 加 github 原始 URL。

## 2. 安装 VirtualBox（免重启）

    .\VirtualBox-6.1.50-161033-Win.exe -extract
    msiexec /i "%TEMP%\VirtualBox-6.1.50-r161033.msi" /qn ADDLOCAL=VBoxApplication

## 3. 创建 Ubuntu 虚拟机

1) 生成密钥：OpenSSH-Win64\ssh-keygen.exe -t ed25519 -f keys\id_ed25519 -N ""
2) 用 diskpart 创建 32 MB VHD 并格式化为 FAT，卷标 CIDATA；写入 cloud-init：

user-data 要点：

    #cloud-config
    hostname: sagemath
    users:
      - default
      - name: sage
        groups: [adm, sudo]
        sudo: ALL=(ALL) NOPASSWD:ALL
        lock_passwd: false
        plain_text_passwd: sage
        ssh_authorized_keys:
          - <id_ed25519.pub 内容>
    ssh_pwauth: true
    runcmd:
      - [ bash, -c, "systemctl enable --now ssh" ]

meta-data：

    instance-id: sagemath-001
    local-hostname: sagemath

3) 磁盘：VBoxManage clonemedium disk jammy-....vmdk sage-root.vdi --format VDI
        VBoxManage modifymedium disk sage-root.vdi --resize 14336
4) 建 VM（headless、NAT、端口转发 127.0.0.1:2222->22、127.0.0.1:8888->8888），
   挂载 sage-root.vdi（SATA0）与 seed.vhd（SATA1），启动。
5) 约 40 秒后：

    ssh -i keys\id_ed25519 -p 2222 sage@127.0.0.1

   注意：**不要让 VirtualBox 重新生成网卡随机 MAC 后仍用 cloud-init 的 MAC 匹配配置**。
   建议在 guest 中把 /etc/netplan/50-cloud-init.yaml 改为按接口名匹配（无 match 段）：

    network:
      version: 2
      ethernets:
        enp0s3:
          dhcp4: true
          dhcp6: true

6) 添加 swap（可选）：sudo fallocate -l 2G /swapfile && mkswap && swapon，写入 /etc/fstab。

## 4. 安装 SageMath

    scp -i keys\id_ed25519 -P 2222 SageMath-10.9-x86_64.AppImage sage@127.0.0.1:/home/sage/
    ssh ... "sudo mkdir -p /opt/sagemath && sudo mv ~/SageMath-10.9-x86_64.AppImage /opt/sagemath/"
    ssh ... "cd /opt/sagemath && chmod +x SageMath-10.9-x86_64.AppImage && ./SageMath-10.9-x86_64.AppImage --appimage-extract"

   并在 guest 中创建 /usr/local/bin/sage（转发到 AppRun）：

    #!/bin/sh
    exec /opt/sagemath/squashfs-root/AppRun "$@"

   注意：AppRun 的脚本要求 SAGE_ROOT 等环境；直接 exec AppRun 即可（AppRun 内部设置）。

## 5. JupyterLab 服务

/etc/systemd/system/sagemath-jupyter.service：

    [Unit]
    Description=SageMath 10.9 JupyterLab
    After=network-online.target
    Wants=network-online.target

    [Service]
    Type=simple
    User=sage
    Group=sage
    WorkingDirectory=/home/sage
    ExecStart=/opt/sagemath/start-jupyter.sh
    Restart=on-failure
    RestartSec=3

    [Install]
    WantedBy=multi-user.target

/opt/sagemath/start-jupyter.sh：

    #!/bin/bash
    export SAGE_ROOT=/opt/sagemath/squashfs-root/app_root
    export SAGE_LOCAL=$SAGE_ROOT/local
    export PATH=$SAGE_LOCAL/bin:/usr/local/bin:/usr/bin:/bin
    export JUPYTER_TOKEN=sage
    mkdir -p /home/sage/notebooks
    cd /home/sage
    exec "$SAGE_LOCAL/bin/jupyter" lab --no-browser --ip=0.0.0.0 --port=8888 --notebook-dir=/home/sage/notebooks

启用：

    sudo systemctl daemon-reload
    sudo systemctl enable --now sagemath-jupyter

## 6. 清理与快照

    sudo apt-get clean; sudo fstrim -av; sudo poweroff

    VBoxManage modifymedium disk sage-root.vdi --compact
    VBoxManage snapshot SageMath take clean-baseline

## 7. Windows 启动层

把本仓库 dist/SageMath-Windows 下的 tools/（SageMath.ps1、便携 OpenSSH、keys、ico）、
*.cmd、docs/ 复制到交付目录；修改 tools/SageMath.ps1 中的端口（如不同）即可。
启动器会自动查找 VirtualBox、修复私钥 ACL、启动/恢复虚拟机并等待 SSH 就绪。

## 8. 已知注意事项

- 虚拟机重建后 MAC 变化会破坏 cloud-init 的 MAC 匹配网络配置（见 3.5 节）；
- 私钥 ACL 必须仅当前用户可读（启动器会自动修复）；
- 主机内存 4 GB 时虚拟机建议不超过 1 GB，并在 guest 内配置 swap；
- 若本机启用 Hyper-V/WSL2，VirtualBox 6.1 会变慢（本项目不依赖它们）。
