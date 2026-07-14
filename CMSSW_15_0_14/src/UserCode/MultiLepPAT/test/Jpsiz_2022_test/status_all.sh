echo '=== Fetching status of 2022C (in background) ==='
(cd 2022C && source status.sh) &
echo '=== Fetching status of 2022D (in background) ==='
(cd 2022D && source status.sh) &
echo '=== Fetching status of 2022E (in background) ==='
(cd 2022E && source status.sh) &
echo '=== Fetching status of 2022F (in background) ==='
(cd 2022F && source status.sh) &
echo '=== Fetching status of 2022G (in background) ==='
(cd 2022G && source status.sh) &

echo 'Waiting for all status fetches to finish...'
wait
echo 'All status fetched.'
