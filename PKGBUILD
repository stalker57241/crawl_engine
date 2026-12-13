# Maintainer: stalker57241 <stalker3204@gmail.com>
pkgname=crawl_engine
pkgver=0.1.1
pkgrel=1
pkgdesc="Lightweight C terminal game engine with ECS"
arch=('x86_64')
url="https://github.com/stalker57241/crawl_engine"
license=('MIT')
source=("$pkgname-$pkgver.tar.gz::https://github.com/stalker57241/crawl_engine/archive/v$pkgver.tar.gz")
sha256sums=('SKIP')

build() {
    local cmake_options=(
        -B build
        -S "$pkgname-$pkgver"
        -DCMAKE_BUILD_TYPE=None
        -DCMAKE_INSTALL_PREFIX=/usr
        -DCMAKE_INSTALL_LIBDIR=lib
    )
    cmake "${cmake_options[@]}"
    cmake --build build
}

package() {
    DESTDIR="$pkgdir" cmake --install build
}
