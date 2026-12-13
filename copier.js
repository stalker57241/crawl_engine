document.querySelectorAll('.copy-btn').forEach(function (btn) {
    btn.dataset.original = btn.textContent;
    btn.addEventListener('click', function () {
        var targetId = btn.getAttribute('data-target');
        var codeEl = document.getElementById(targetId);
        if (!codeEl) return;

        var text = codeEl.innerText;

        if (navigator.clipboard && window.isSecureContext) {
            navigator.clipboard.writeText(text).then(function () {
                showCopied(btn);
            }).catch(function () {
                fallbackCopy(text, btn);
            });
        } else {
            fallbackCopy(text, btn);
        }
    });
});

function fallbackCopy(text, btn) {
    var ta = document.createElement('textarea');
    ta.value = text;
    ta.style.position = 'fixed';
    ta.style.opacity = '0';
    document.body.appendChild(ta);
    ta.select();
    try {
        document.execCommand('copy');
        showCopied(btn);
    } catch (e) {
        console.error('Copy failed', e);
    }
    document.body.removeChild(ta);
}

function showCopied(btn) {
    var copiedLabel = btn.getAttribute('data-copied') || 'Copied';
    btn.textContent = copiedLabel;
    btn.classList.add('copied');
    setTimeout(function () {
        btn.textContent = btn.dataset.original;
        btn.classList.remove('copied');
    }, 1500);
}