# What the Linux tests need, for a computer of our own. `.avrea/workflows/ci.yml` installs the same packages.
FROM ubuntu:24.04
ARG UID=1000
RUN apt-get update -qq && DEBIAN_FRONTEND=noninteractive apt-get install -yqq --no-install-recommends \
    ca-certificates curl rsync unzip xz-utils git python3 sudo clang-19 lld-19 libwebkitgtk-6.0-dev \
    libwayland-dev libxkbcommon-dev libxcb1-dev libxcb-randr0-dev libfreetype-dev libharfbuzz-dev libfontconfig-dev mesa-vulkan-drivers \
    xvfb xauth openbox xcompmgr x11-utils dbus-daemon dbus-bin dunst gnome-keyring xfce4-panel xdotool xclip wmctrl imagemagick tesseract-ocr fonts-dejavu-core \
    libnss3 libnspr4 libasound2t64 libatk-bridge2.0-0t64 libcups2t64 libgbm1 libxcomposite1 libxdamage1 libxrandr2 > /dev/null
RUN set -e; get() { curl -fsSL --retry 3 -o "/tmp/$1" "$2" && echo "$3  /tmp/$1" | sha256sum -c -; }; \
    get blood.tgz https://github.com/anomalyco/blood/releases/download/v0.0.22/blood-0.0.22-linux-x86_64.tar.gz f2189452575967f00d754e8a9c67dc6a915f9d8e8110b65514dcf52547e20b7b; \
    get wgpu.zip https://github.com/gfx-rs/wgpu-native/releases/download/v29.0.1.1/wgpu-linux-x86_64-release.zip 95a4d90c071005a98d03eab348beaa6b07e16eb00d1dcdb9f8348f75eb97ec5a; \
    mkdir /opt/blood; tar xzf /tmp/blood.tgz -C /opt/blood; ln -s "$(find /opt/blood -name blood -type f | head -1)" /usr/local/bin/blood; \
    unzip -q /tmp/wgpu.zip 'include/*' 'lib/libwgpu_native.so' -d /usr/local; ldconfig; rm /tmp/blood.tgz /tmp/wgpu.zip
# The same Node.js as in `ci.yml`, checked against the list that comes with it.
RUN set -e; cd /tmp; name=$(curl -fsSL https://nodejs.org/dist/latest-v24.x/SHASUMS256.txt | grep -o 'node-.*-linux-x64.tar.xz' | head -1); \
    curl -fsSLO "https://nodejs.org/dist/latest-v24.x/$name"; curl -fsSL https://nodejs.org/dist/latest-v24.x/SHASUMS256.txt | grep " $name$" | sha256sum -c -; \
    tar xJf "$name" -C /usr/local --strip-components=1; rm "$name"
RUN userdel -r ubuntu 2>/dev/null; useradd -m -u $UID tester && echo 'tester ALL=(ALL) NOPASSWD: ALL' > /etc/sudoers.d/tester \
    && install -d -o tester /home/tester/.cache /home/tester/.npm /repo
USER tester
