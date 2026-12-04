#!/bin/bash

# Script de sauvegarde pour Colonies
# Enregistre votre travail, récupère celui de votre binôme, puis envoie le tout sur GitHub.

echo "💾 Sauvegarde Colonies"
echo "=========================================="
echo ""

if [ ! -d .git ]; then
    echo "❌ Ce n'est pas un dépôt Git : lancez ce script depuis la racine de votre projet."
    exit 1
fi

CURRENT_BRANCH=$(git branch --show-current)
if [ "$CURRENT_BRANCH" != "main" ]; then
    echo "⚠️  Vous n'êtes pas sur la branche 'main' (actuellement sur '$CURRENT_BRANCH')"
    read -p "Voulez-vous retourner sur 'main' ? (o/N) " -n 1 -r
    echo ""
    if [[ $REPLY =~ ^[Oo]$ ]] && git checkout main; then
        :
    else
        echo "❌ Sauvegarde annulée"
        exit 1
    fi
fi

if [ -z "$(git config user.name)" ] || [ -z "$(git config user.email)" ]; then
    echo "❌ Git ne connaît pas encore votre nom : lancez d'abord ./setup.sh"
    exit 1
fi

# git pull (dans les scripts, CLion ou le terminal) fusionne le travail du binôme
git config --local pull.rebase false

conflict_help() {
    echo ""
    echo "⚠️  ═══════════════════════════════════════════════"
    echo "⚠️  CONFLIT : vous et votre binôme avez modifié les mêmes lignes."
    echo "⚠️  ═══════════════════════════════════════════════"
    echo ""
    echo "Votre travail est enregistré sur votre machine, mais pas encore envoyé."
    echo ""
    echo "📋 Fichiers en conflit :"
    git diff --name-only --diff-filter=U | sed 's/^/   • /'
    echo ""
    echo "Dans chacun de ces fichiers, Git a placé les deux versions :"
    echo "   <<<<<<< HEAD"
    echo "   (votre version)"
    echo "   ======="
    echo "   (la version de votre binôme)"
    echo "   >>>>>>> ..."
    echo ""
    echo "1. Gardez la bonne version (ou combinez les deux), avec votre binôme"
    echo "2. Supprimez les lignes <<<<<<<, ======= et >>>>>>>"
    echo "3. Relancez ./save.sh"
    echo ""
}

# Refuser d'enregistrer des fichiers qui contiennent encore des marqueurs de conflit
check_markers() {
    local files
    files=$( { git diff --name-only HEAD 2>/dev/null; git diff --name-only --diff-filter=U; git ls-files --others --exclude-standard; } | sort -u)
    [ -z "$files" ] && return 0
    local bad
    bad=$(echo "$files" | while IFS= read -r f; do
        [ -f "$f" ] && grep -qE '^(<<<<<<<|>>>>>>>)( |$)' "$f" && echo "$f"
    done)
    if [ -n "$bad" ]; then
        echo "❌ Ces fichiers contiennent encore des marqueurs de conflit :"
        echo "$bad" | sed 's/^/   • /'
        echo ""
        echo "   Supprimez les lignes <<<<<<<, ======= et >>>>>>> puis relancez ./save.sh"
        exit 1
    fi
}

# 1. Terminer un conflit en cours de résolution
if git rev-parse -q --verify MERGE_HEAD >/dev/null; then
    check_markers
    git add -A
    if ! git commit --quiet --no-edit; then
        echo "❌ Impossible d'enregistrer la résolution du conflit."
        exit 1
    fi
    echo "✅ Conflit résolu"
    echo ""
fi

# 2. Enregistrer vos modifications (fichiers nouveaux, modifiés ou supprimés)
if [ -n "$(git status --porcelain)" ]; then
    check_markers
    echo "📝 Fichiers modifiés :"
    echo ""
    git status --short
    echo ""

    if [ $# -eq 0 ]; then
        echo "💬 Message de sauvegarde (optionnel, Entrée pour un message automatique)"
        read -r -p "Message : " SAVE_MSG
    else
        SAVE_MSG="$*"
    fi
    [ -z "$SAVE_MSG" ] && SAVE_MSG="save: $(date '+%d/%m/%Y %H:%M')"

    read -p "Confirmer la sauvegarde ? (o/N) " -n 1 -r
    echo ""
    if [[ ! $REPLY =~ ^[Oo]$ ]]; then
        echo "❌ Sauvegarde annulée"
        exit 1
    fi

    git add -A
    if ! git commit --quiet -m "$SAVE_MSG"; then
        echo "❌ Impossible d'enregistrer vos modifications."
        exit 1
    fi
    echo "✅ Modifications enregistrées : $SAVE_MSG"
    echo ""
fi

# 3. Récupérer le travail de votre binôme
echo "🔄 Synchronisation avec votre binôme..."
if ! git fetch --quiet origin main; then
    echo ""
    echo "❌ Impossible de joindre GitHub. Votre travail est enregistré sur votre machine :"
    echo "   relancez ./save.sh une fois connecté pour l'envoyer."
    exit 1
fi

if [ "$(git rev-list --count main..origin/main)" != "0" ]; then
    echo "📥 Récupération du travail de votre binôme :"
    git log --oneline --no-decorate main..origin/main | sed 's/^/   • /'
    if ! git pull --quiet --no-rebase --no-edit origin main; then
        if git diff --name-only --diff-filter=U | grep -q .; then
            conflict_help
        else
            echo ""
            echo "❌ Erreur lors de la récupération. Consultez votre enseignant(e) si le problème persiste."
        fi
        exit 1
    fi
fi

# 4. Envoyer sur GitHub
if [ "$(git rev-list --count origin/main..main)" = "0" ]; then
    echo ""
    echo "✅ Rien de nouveau à envoyer : tout votre travail est déjà sur GitHub."
    echo ""
    exit 0
fi

echo "📤 Envoi sur GitHub..."
if ! git push --quiet origin main; then
    echo ""
    echo "❌ L'envoi sur GitHub a échoué : votre travail est enregistré sur votre machine,"
    echo "   mais pas sur GitHub. Relancez ./save.sh."
    exit 1
fi

echo ""
echo "=========================================="
echo "✅ SAUVEGARDE RÉUSSIE : votre travail est sur GitHub."
echo "=========================================="
echo ""
echo "📍 Prochaines étapes :"
echo "   • Tester avec : ./test-local.sh N"
echo "   • Soumettre avec : ./submit.sh N"
echo ""
