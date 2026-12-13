#!/bin/bash
# Adds the crawl_engine repository to pacman.conf
# Run with sudo: sudo bash add-repo.sh


set -e

REPO_NAME="crawl_engine"
REPO_SERVER="https://stalker57241.github.io/crawl_engine/x86_64"
PACMAN_CONF="/etc/pacman.conf"
KEY_ID="310ED4DC57879D93"
KEY_URL="https://stalker57241.github.io/crawl_engine/x86_64/public.key"

# Root check
if [[ $EUID -ne 0 ]]; then
    echo "Error: run this script with sudo." >&2
    exit 1
fi

# Skip if the repo is already present
if grep -q "^\[$REPO_NAME\]" "$PACMAN_CONF"; then
    echo "Repository [$REPO_NAME] already exists in $PACMAN_CONF. Nothing to do."
    exit 0
fi

# Import and locally sign the repository key
echo "Importing repository key..."
KEY_TMP="$(mktemp)"
trap 'rm -f "$KEY_TMP"' EXIT
curl -fsSL "$KEY_URL" -o "$KEY_TMP"
pacman-key --add "$KEY_TMP"
pacman-key --lsign-key "$KEY_ID"
rm -f "$KEY_TMP"
trap - EXIT

# Backup the config
BACKUP="${PACMAN_CONF}.bak.$(date +%Y%m%d_%H%M%S)"
cp "$PACMAN_CONF" "$BACKUP"
echo "Backup created: $BACKUP"

# Insert the repo section before [core]
if grep -q "^\[core\]" "$PACMAN_CONF"; then
    sed -i "/^\[core\]/i \\
[$REPO_NAME]\\
SigLevel = Required DatabaseOptional\\
Server = $REPO_SERVER\\
" "$PACMAN_CONF"
    echo "Repository [$REPO_NAME] added before [core]."
else
    # Fallback: append to the end of the file
    cat >> "$PACMAN_CONF" <<EOF

[$REPO_NAME]
SigLevel = Required DatabaseOptional
Server = $REPO_SERVER
EOF
    echo "Repository [$REPO_NAME] appended to $PACMAN_CONF."
fi

# Sync package databases
echo "Syncing pacman databases..."
pacman -Sy

echo "Done. Install the package with: sudo pacman -S $REPO_NAME"
