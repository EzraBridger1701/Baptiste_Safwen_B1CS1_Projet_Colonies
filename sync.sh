#!/bin/bash

# Script de synchronisation pour Colonies
# Récupère le travail de votre binôme, sans envoyer le vôtre (pour cela : ./save.sh).

echo "🔄 Synchronisation Colonies"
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
        echo "❌ Synchronisation annulée"
        exit 1
    fi
fi

# git pull (dans les scripts, CLion ou le terminal) fusionne le travail du binôme
git config --local pull.rebase false

conflict_help() {
    echo ""
    echo "⚠️  ═══════════════════════════════════════════════"
    echo "⚠️  CONFLIT : vous et votre binôme avez modifié les mêmes lignes."
    echo "⚠️  ═══════════════════════════════════════════════"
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
    echo "3. Lancez ./save.sh"
    echo ""
}

if git rev-parse -q --verify MERGE_HEAD >/dev/null; then
    echo "⚠️  Un conflit est en cours de résolution."
    conflict_help
    exit 1
fi

echo "📡 Vérification des modifications sur GitHub..."
if ! git fetch --quiet origin main; then
    echo ""
    echo "❌ Impossible de joindre GitHub. Vérifiez votre connexion puis recommencez."
    exit 1
fi

BEHIND=$(git rev-list --count main..origin/main)
AHEAD=$(git rev-list --count origin/main..main)
HAS_LOCAL_CHANGES=false
[ -n "$(git status --porcelain)" ] && HAS_LOCAL_CHANGES=true

if [ "$BEHIND" = "0" ]; then
    echo ""
    echo "✅ Vous êtes déjà à jour avec votre binôme !"
    if [ "$HAS_LOCAL_CHANGES" = true ] || [ "$AHEAD" != "0" ]; then
        echo ""
        echo "💡 Une partie de votre travail n'est pas encore sur GitHub : lancez ./save.sh"
    fi
    echo ""
    exit 0
fi

echo ""
echo "📥 Récupération du travail de votre binôme :"
git log --oneline --no-decorate main..origin/main | sed 's/^/   • /'
echo ""

if git pull --quiet --no-rebase --no-edit origin main; then
    echo ""
    echo "✅ Synchronisation réussie !"
    echo ""
    if [ "$HAS_LOCAL_CHANGES" = true ] || [ "$AHEAD" != "0" ]; then
        echo "💡 Votre propre travail est conservé. Pensez à le sauvegarder : ./save.sh"
    else
        echo "💡 Vous pouvez maintenant continuer à travailler."
    fi
    echo ""
    exit 0
fi

if git diff --name-only --diff-filter=U | grep -q .; then
    conflict_help
    exit 1
fi

echo ""
echo "⚠️  Vous avez des modifications non sauvegardées dans les fichiers"
echo "   que votre binôme a modifiés : rien n'a été changé chez vous."
echo ""
echo "💡 Lancez ./save.sh : il sauvegarde votre travail, puis récupère celui de votre binôme."
echo ""
exit 1
