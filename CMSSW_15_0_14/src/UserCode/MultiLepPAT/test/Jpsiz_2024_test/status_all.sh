echo '=== Fetching status of 2024A (in background) ==='
(cd 2024A && source status.sh) &
echo '=== Fetching status of 2024B (in background) ==='
(cd 2024B && source status.sh) &
echo '=== Fetching status of 2024C (in background) ==='
(cd 2024C && source status.sh) &
echo '=== Fetching status of 2024D (in background) ==='
(cd 2024D && source status.sh) &
echo '=== Fetching status of 2024E (in background) ==='
(cd 2024E && source status.sh) &
echo '=== Fetching status of 2024F (in background) ==='
(cd 2024F && source status.sh) &
echo '=== Fetching status of 2024G (in background) ==='
(cd 2024G && source status.sh) &
echo '=== Fetching status of 2024H (in background) ==='
(cd 2024H && source status.sh) &
echo '=== Fetching status of 2024I (in background) ==='
(cd 2024I && source status.sh) &
echo '=== Fetching status of 2024J (in background) ==='
(cd 2024J && source status.sh) &

echo 'Waiting for all status fetches to finish...'
wait
echo 'All status fetched.'
