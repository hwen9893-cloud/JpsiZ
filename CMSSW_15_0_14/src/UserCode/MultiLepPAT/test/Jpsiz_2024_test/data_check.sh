voms-proxy-init -voms cms
for NAME in B C D; do
  case $NAME in
    B) VERS="1" ;;
    C) VERS="1 2 3 4" ;;
    D) VERS="1 2" ;;
  esac
  for VER in $VERS; do
    for STREAM in Muon0 Muon1; do
      DS="/$STREAM/Run2023$NAME-22Sep2023-v$VER/MINIAOD"
      N=$(dasgoclient -query="dataset=$DS" | wc -l)
      echo "$DS  ->  $N (expect 1)"
    done
  done
done
