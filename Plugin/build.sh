while getopts "c" flag; do
    case $flag in
        c)
            cmake -B builds
        ;;
        \?)
            echo "Invalid flag"
            exit
        ;;
    esac
done

cmake --build builds -j4
