voms-proxy-init -voms cms
for NAME in C D E F G; do
  case $NAME in
    C) IOV="22Sep2023-v1" ;;
    D) IOV="22Sep2023-v1" ;;
    E) IOV="22Sep2023-v1" ;;
    F) IOV="19Dec2023-v1" ;;
    G) IOV="19Dec2023-v2" ;;
  esac
  DS="/Muon/Run2022${NAME}-${IOV}/MINIAOD"
  N=$(dasgoclient -query="dataset=$DS" | wc -l)
  echo "$DS  ->  $N (expect 1)"
done
