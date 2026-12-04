#!/bin/bash

# Lance les tests des parties 1 à N, dans l'ordre, avec une vérification mémoire.
# Une partie ne compte que si les précédentes sont validées : on s'arrête au premier échec.

if [ $# -ne 1 ] || ! [[ "$1" =~ ^[1-9][0-9]*$ ]]; then
    echo "Usage: $0 <numéro_partie>"
    echo "Exemple : $0 1"
    exit 1
fi

LAST=$1

case "$(uname -s)" in
    Linux*)  MACHINE=Linux;;
    Darwin*) MACHINE=Mac;;
    *)       MACHINE=Windows;;
esac

MODE=none
if command -v valgrind &> /dev/null; then
    MODE=valgrind
elif [ "$MACHINE" != "Windows" ]; then
    MODE=asan
fi

echo "🐜 Colonies - Tests des parties 1 à $LAST"
echo "=========================================="
case "$MODE" in
    valgrind) echo "Vérification mémoire : Valgrind";;
    asan)     echo "Vérification mémoire : AddressSanitizer";;
    none)     echo "⚠️  Pas de vérification mémoire sur Windows : elle sera faite lors de la soumission";;
esac
echo ""

REPORT=output/rapport.md
mkdir -p output
export COLONIES_REPORT="$REPORT"

# Termine le rapport par une phrase, l'affiche et quitte.
finish() {
    if [ -n "$1" ]; then
        printf '\n%s\n' "$1" >> "$REPORT"
    fi
    echo ""
    echo "📄 Rapport : $REPORT"
    exit "$2"
}

make clean > /dev/null 2>&1

for ((PART = 1; PART <= LAST; PART++)); do
    if [ ! -d "tests/part$PART" ]; then
        echo "❌ Les tests de la partie $PART ne sont pas dans votre dépôt."
        echo "   Vérifiez que vous avez fusionné la Pull Request de cette partie, puis lancez ./sync.sh"
        echo "# Partie $PART : tests absents" > "$REPORT"
        finish "Fusionnez la Pull Request de cette partie, puis lancez \`./sync.sh\`." 1
    fi

    echo "--- Partie $PART ---"
    export COLONIES_PART="$PART"
    if [ "$MODE" = "asan" ]; then
        BUILD="make SANITIZE=1 test_part$PART"
    else
        BUILD="make test_part$PART"
    fi
    if ! $BUILD > compile.log 2>&1; then
        cat compile.log
        echo ""
        echo "❌ Erreurs de compilation (partie $PART)"
        echo "# Partie $PART : le code ne compile pas" > "$REPORT"
        finish "Corrigez la première erreur affichée dans le terminal, puis relancez \`./test-local.sh $LAST\`." 1
    fi

    if [ "$MODE" = "valgrind" ]; then
        valgrind --leak-check=full --show-leak-kinds=definite --error-exitcode=99 -q "./test_part$PART"
    else
        ASAN_OPTIONS=abort_on_error=0:exitcode=99 "./test_part$PART"
    fi
    CODE=$?
    if [ "$CODE" -ne 0 ]; then
        echo ""
        echo "❌ La partie $PART n'est pas validée. Corrigez-la avant de continuer."
        if [ "$CODE" -eq 99 ]; then
            finish "**Erreur mémoire** : les détails sont dans le terminal." 1
        fi
        finish "" 1
    fi
    echo "✅ Partie $PART validée"
    echo ""
done

rm -f compile.log
echo "=========================================="
echo "✅ Parties 1 à $LAST validées : vous pouvez soumettre avec ./submit.sh $LAST"
if [ "$MODE" = "none" ]; then
    finish "**Tout est validé** : soumettez avec \`./submit.sh $LAST\`. La mémoire sera vérifiée à la soumission, car elle ne peut pas l'être sous Windows." 0
fi
finish "**Tout est validé** : soumettez avec \`./submit.sh $LAST\`." 0
