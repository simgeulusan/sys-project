# User Manual

Start the system first with `./scripts/start.sh`.

## CLI Commands
- Add student: `./sis add --id 1001 --name Ali --surname Yilmaz --dept CSE --email ali@school.edu`
- List students: `./sis list`
- Update student: `./sis update --id 1001 --email ali.yilmaz@school.edu --dept SWE`
- Delete student: `./sis delete --id 1001`

## Running Tests
    docker exec -e SIS_RUN_INTEGRATION_TESTS=1 sis-app /app/build/sis_tests

## Logs
Logs are recorded inside the container at `/tmp/sis.log`.
