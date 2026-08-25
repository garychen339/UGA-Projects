public class ItemType {

    private int value;

    public ItemType(int num){
        this.value = num;

    }

    public void initialize(int num) {
        this.value = num;

    }

    public int getValue() {
        return value;

    }

    public int compareTo(ItemType item) {
        if (this.value < item.getValue()) {
            return -1;
        }
        else if (this.value > item.getValue()) {
            return 1;
        }
        else {
            return 0;
        }
    }
}
