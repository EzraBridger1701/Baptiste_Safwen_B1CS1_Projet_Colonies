#!/bin/bash

# Soumet la partie N : pousse votre code, puis un tag submit/... qui déclenche la validation.

set -e

if [ $# -ne 1 ] || ! [[ "$1" =~ ^[1-9][0-9]*$ ]]; then
    echo "Usage: $0 <numéro_partie>"
    echo "Exemple : $0 1"
    exit 1
fi

PART=$1
BRANCH=$(git branch --show-current)
DEFAULT=$(git symbolic-ref --quiet --short refs/remotes/origin/HEAD 2>/dev/null | sed 's#^origin/##')
DEFAULT=${DEFAULT:-main}

echo "🚀 Soumission Colonies - Partie $PART"
echo "=========================================="
echo ""

if [ "$BRANCH" != "$DEFAULT" ]; then
    echo "❌ Vous êtes sur la branche '$BRANCH'. Revenez sur '$DEFAULT' avant de soumettre."
    exit 1
fi

if [ -n "$(git status --porcelain)" ]; then
    echo "❌ Vous avez des modifications non sauvegardées :"
    git status --short
    echo ""
    echo "   Lancez ./save.sh puis recommencez."
    exit 1
fi

git fetch --quiet origin "$DEFAULT"
if [ "$(git rev-parse HEAD)" != "$(git rev-parse "origin/$DEFAULT")" ]; then
    echo "❌ Votre dépôt n'est pas synchronisé avec GitHub. Lancez ./save.sh puis recommencez."
    exit 1
fi

echo "Dernier commit : $(git log -1 --pretty=format:'%h - %s')"
echo ""
read -p "Confirmer la soumission de la partie $PART ? (o/N) " -n 1 -r
echo ""
if [[ ! $REPLY =~ ^[Oo]$ ]]; then
    echo "❌ Soumission annulée"
    exit 1
fi

TAG="submit/part$PART-$(date -u +%Y%m%d-%H%M%S)"
git tag "$TAG"
git push --quiet origin "$TAG"

echo ""
echo "✅ Partie $PART soumise ($TAG)"
echo ""
echo "Résultat dans une minute environ, sur la page GitHub de votre dépôt, section Releases."
echo "Vous pouvez soumettre à nouveau : la dernière soumission compte."
